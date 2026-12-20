using System;
using System.Collections;
using System.Globalization;
using System.IO;
using System.Text;
using BepInEx;
using BepInEx.Configuration;
using HarmonyLib;
using UnityEngine;

namespace GoldenMasterMod
{
    [BepInPlugin("com.cupheadrust.goldenmaster", "Cuphead Golden Master Recorder", "1.2.0")]
    public class GoldenMasterPlugin : BaseUnityPlugin
    {
        private const string DefaultRustTracesDir =
            @"D:\CupheadProyecto\Unificado\CupheadRustByYisusFP\core\src\tests\traces";

        private static GoldenMasterPlugin instance;

        private ConfigEntry<string> cfgOutputDir;
        private ConfigEntry<bool> cfgAutoRecord;
        private ConfigEntry<float> cfgMaxSeconds;
        private ConfigEntry<bool> cfgCaptureScreenshots;
        private ConfigEntry<int> cfgScreenshotEvery;
        private ConfigEntry<string> cfgScreenshotFrames;
        private ConfigEntry<bool> cfgHideOverlayOnShot;

        private bool recording;
        private bool autoRecordedThisLevel;
        private bool parryPauseActive;
        private bool pendingParryHit;
        private bool parryEmittedThisPause;
        private StreamWriter writer;
        private string currentPath;
        private string lastSavedFile = "";
        private int frameIndex;
        private float elapsed;
        private DamageReceiver[] cachedEnemyReceivers;
        private int receiverRefreshCountdown;
        private readonly AvCapture avCapture = new AvCapture();
        private readonly EvCapture evCapture = new EvCapture();
        private readonly ShotCapture shotCapture = new ShotCapture();
        private readonly BossCapture bossCapture = new BossCapture();
        private readonly FrameCapture frameCapture = new FrameCapture();
        private Level recordedLevel;

        private struct PreTickInput
        {
            public bool valid;
            public float dt;
            public int moveX;
            public int moveY;
            public bool jumpPressed;
            public bool jumpHeld;
            public bool dashPressed;
            public bool dashHeld;
            public bool lockHeld;
            public bool shootHeld;
            public bool exPressed;
            public float preX;
            public float preY;
        }

        private PreTickInput pendingInput;
        private bool hasPreTarget;
        private float preTargetX;
        private float preTargetY;

        private void Awake()
        {
            instance = this;
            string fallbackDir = Path.Combine(Paths.BepInExRootPath, "GoldenMasterTraces");
            string initialDir = Directory.Exists(DefaultRustTracesDir) ? DefaultRustTracesDir : fallbackDir;

            cfgOutputDir = Config.Bind("General", "OutputDirectory", initialDir,
                "Carpeta donde se guardan las trazas .csv para cargo test.");
            cfgAutoRecord = Config.Bind("General", "AutoRecordOnBattleStart", true,
                "Grabar automaticamente al iniciar una pelea (tras WALLOP!).");
            cfgMaxSeconds = Config.Bind("General", "MaxSeconds", 180f,
                "Duracion maxima automatica de cada traza en segundos.");
            cfgCaptureScreenshots = Config.Bind("Screenshots", "Enabled", false,
                "Guardar capturas PNG de Steam en los cuadros indicados dentro de <traza>_frames/.");
            cfgScreenshotEvery = Config.Bind("Screenshots", "EveryNFrames", 6,
                "Capturar 1 PNG cada N cuadros (o dentro de los rangos indicados). 0 = solo manual con F10.");
            cfgScreenshotFrames = Config.Bind("Screenshots", "Frames", "",
                "Lista opcional de cuadros o rangos (ej. \"0,60,120,200-260\"). Vacio = usa EveryNFrames.");
            cfgHideOverlayOnShot = Config.Bind("Screenshots", "HideOverlayOnShot", true,
                "Ocultar el recuadro [GM REC] en los cuadros donde se toma captura.");

            var harmony = new Harmony("com.cupheadrust.goldenmaster");
            harmony.PatchAll(typeof(MotorPatches));
            StartCoroutine(EndOfFrameCaptureLoop());

            Logger.LogInfo("GoldenMasterMod cargado. OutputDir=" + cfgOutputDir.Value);
        }

        private void ResetForLevelTransition(string reason)
        {
            if (recording)
            {
                StopRecording(reason);
            }
            autoRecordedThisLevel = false;
            recordedLevel = null;
            parryPauseActive = false;
            pendingParryHit = false;
            parryEmittedThisPause = false;
            cachedEnemyReceivers = null;
            receiverRefreshCountdown = 0;
        }

        private void Update()
        {
            if (Level.Current == null)
            {
                ResetForLevelTransition("level_null");
                return;
            }

            if (recordedLevel != null && !object.ReferenceEquals(Level.Current, recordedLevel))
            {
                // Retry / reinicio: Level.Current es otra instancia; si seguia grabando termina aqui y la
                // pelea nueva se graba en su propio archivo (tambien rearma autoRecord si ya habia parado).
                ResetForLevelTransition("level_changed_update");
            }

            if (Input.GetKeyDown(KeyCode.F9))
            {
                if (recording)
                {
                    StopRecording("f9");
                }
                else
                {
                    StartRecording();
                }
            }
            if (Input.GetKeyDown(KeyCode.F10))
            {
                if (recording)
                {
                    frameCapture.RequestManualShot();
                }
                else
                {
                    cfgCaptureScreenshots.Value = !cfgCaptureScreenshots.Value;
                }
            }
        }

        private IEnumerator EndOfFrameCaptureLoop()
        {
            var waitEnd = new WaitForEndOfFrame();
            while (true)
            {
                yield return waitEnd;
                if (recording && frameCapture.HasPendingFrame)
                {
                    frameCapture.CaptureEndOfFrame();
                }
            }
        }

        private void OnGUI()
        {
            if (Level.Current == null)
            {
                return;
            }
            if (recording && cfgHideOverlayOnShot.Value && frameCapture.HasPendingFrame)
            {
                return;
            }

            GUIStyle style = new GUIStyle(GUI.skin.box);
            style.fontSize = 14;
            style.alignment = TextAnchor.MiddleLeft;

            if (recording)
            {
                GUI.color = new Color(1f, 0.35f, 0.35f, 0.95f);
                string shotsPart = (cfgCaptureScreenshots.Value || frameCapture.CapturedCount > 0)
                    ? string.Format(CultureInfo.InvariantCulture, " | {0} png", frameCapture.CapturedCount)
                    : "";
                string msg = string.Format(
                    CultureInfo.InvariantCulture,
                    "[GM REC] {0:0.0}s / {1}f{2} (F9 parar | F10 png)",
                    elapsed, frameIndex, shotsPart);
                GUI.Box(new Rect(12, 12, 370, 28), msg, style);
            }
            else
            {
                GUI.color = new Color(0.85f, 1f, 0.85f, 0.85f);
                string shotState = cfgCaptureScreenshots.Value ? "PNG:ON" : "PNG:OFF";
                string msg = string.IsNullOrEmpty(lastSavedFile)
                    ? "[GM] Listo (F9 grabar | F10 " + shotState + ")"
                    : "[GM] F9 grabar | F10 " + shotState + " | " + lastSavedFile;
                GUI.Box(new Rect(12, 12, 480, 28), msg, style);
            }
            GUI.color = Color.white;
        }

        private static string MapLevelId(Levels lvl)
        {
            switch (lvl)
            {
                case Levels.Veggies: return "veggies";
                case Levels.Devil: return "devil";
                case Levels.Slime: return "slime";
                case Levels.Frogs: return "frogs";
                case Levels.Flower: return "flower";
                case Levels.FlyingBlimp: return "blimp";
                default: return lvl.ToString().ToLowerInvariant();
            }
        }

        private void StartRecording()
        {
            try
            {
                string dir = cfgOutputDir.Value;
                if (!Directory.Exists(dir))
                {
                    Directory.CreateDirectory(dir);
                }

                string lvl = Level.Current != null ? MapLevelId(Level.Current.CurrentLevel) : "unknown";
                string fname = string.Format(
                    CultureInfo.InvariantCulture,
                    "trace_{0}_{1}.csv",
                    lvl,
                    DateTime.Now.ToString("yyyyMMdd_HHmmss"));

                currentPath = Path.Combine(dir, fname);
                writer = new StreamWriter(currentPath, false, new UTF8Encoding(false));
                avCapture.Start(currentPath);
                evCapture.Start(currentPath);
                shotCapture.Start(currentPath);
                bossCapture.Start(currentPath);
                frameCapture.Start(
                    currentPath,
                    cfgCaptureScreenshots.Value,
                    cfgScreenshotEvery.Value,
                    cfgScreenshotFrames.Value);
                frameIndex = 0;
                elapsed = 0f;
                pendingInput.valid = false;
                parryPauseActive = false;
                pendingParryHit = false;
                parryEmittedThisPause = false;
                cachedEnemyReceivers = null;
                receiverRefreshCountdown = 0;
                recording = true;
                recordedLevel = Level.Current;
                Logger.LogInfo("Grabando Golden Master: " + currentPath);
            }
            catch (Exception ex)
            {
                Logger.LogError("Error iniciando grabacion: " + ex);
                recording = false;
            }
        }

        private void WriteHeader(AbstractPlayerController player, float preX, float preY)
        {
            string lvl = Level.Current != null ? MapLevelId(Level.Current.CurrentLevel) : "veggies";
            int groundY = Level.Current != null ? Level.Current.Ground : -250;
            string mode = Level.Current != null ? Level.Current.mode.ToString() : "Normal";
            string charm = (player.stats != null && player.stats.Loadout != null)
                ? player.stats.Loadout.charm.ToString()
                : "None";
            float meter = player.stats != null ? player.stats.SuperMeter : 0f;
            int startHp = player.stats != null ? player.stats.Health : 3;

            writer.WriteLine("# source=steam");
            writer.WriteLine("# level=" + lvl);
            writer.WriteLine("# mode=" + mode);
            writer.WriteLine("# charm=" + charm);
            if (player.stats != null && player.stats.Loadout != null)
            {
                writer.WriteLine("# weapon=" + player.stats.Loadout.primaryWeapon.ToString());
                writer.WriteLine("# weapon2=" + player.stats.Loadout.secondaryWeapon.ToString());
                writer.WriteLine("# super=" + player.stats.Loadout.super.ToString());
            }
            writer.WriteLine("# seed=0x12345678");
            writer.WriteLine("# start_hp=" + startHp.ToString(CultureInfo.InvariantCulture));
            writer.WriteLine("# super_meter=" + meter.ToString("G9", CultureInfo.InvariantCulture));
            writer.WriteLine("# start_x=" + preX.ToString("G9", CultureInfo.InvariantCulture));
            writer.WriteLine("# start_y=" + preY.ToString("G9", CultureInfo.InvariantCulture));
            if (hasPreTarget)
            {
                writer.WriteLine("# start_target_x=" + preTargetX.ToString("G9", CultureInfo.InvariantCulture));
                writer.WriteLine("# start_target_y=" + preTargetY.ToString("G9", CultureInfo.InvariantCulture));
            }
            writer.WriteLine("# ground_y=" + groundY.ToString(CultureInfo.InvariantCulture));
            writer.WriteLine("# eps=0.05");
            writer.WriteLine("# facing_source=motor");
            writer.WriteLine("# check_boss=0");
            writer.WriteLine("# check_hitboxes=1");
            writer.WriteLine("frame,dt,move_x,move_y,jump_pressed,jump_held,dash_pressed,dash_held,lock_held,shoot_held,ex_pressed,x,y,grounded,facing,hp,boss_hp,parry_hit,paused,shrunk,p_box,b_box,super_meter");
        }

        private void StopRecording(string reason = "manual")
        {
            if (!recording) return;
            recording = false;
            pendingInput.valid = false;
            avCapture.Stop();
            evCapture.Stop();
            shotCapture.Stop();
            bossCapture.Stop();
            frameCapture.Stop();
            if (writer != null)
            {
                writer.Flush();
                writer.Close();
                writer = null;
                lastSavedFile = Path.GetFileName(currentPath);
                Logger.LogInfo(string.Format(
                    CultureInfo.InvariantCulture,
                    "Traza guardada ({0} frames, {1}): {2}",
                    frameIndex, reason, currentPath));
            }
        }

        private void FixedUpdate()
        {
            if (!recording || !parryPauseActive || PauseManager.state != PauseManager.State.Paused)
            {
                return;
            }
            if (Level.Current == null || !Level.Current.Started)
            {
                return;
            }
            var player = PlayerManager.GetPlayer<AbstractPlayerController>(PlayerId.PlayerOne);
            if (player == null || player.input == null || player.input.actions == null)
            {
                return;
            }
            float dt = Time.fixedDeltaTime;
            if (dt <= 0f) return;

            var planePlayer = player as PlanePlayerController;
            var groundPlayer = player as LevelPlayerController;
            ReadPlayerMove(player, groundPlayer, planePlayer, out int moveX, out int moveY);

            Vector3 pos = player.transform.position;
            string groundedStr = groundPlayer != null && groundPlayer.motor != null
                ? (groundPlayer.motor.Grounded ? "1" : "0") : "-";
            int facing = groundPlayer != null && groundPlayer.motor != null
                ? (groundPlayer.motor.TrueLookDirection.x < 0 ? -1 : 1)
                : (player.transform.localScale.x < 0f ? -1 : 1);
            string shrunkStr = planePlayer != null ? (planePlayer.Shrunk ? "1" : "0") : "-";

            WriteFrameRow(
                player, dt, moveX, moveY,
                player.input.actions.GetButtonDown((int)CupheadButton.Jump),
                player.input.actions.GetButton((int)CupheadButton.Jump),
                player.input.actions.GetButtonDown((int)CupheadButton.Dash),
                player.input.actions.GetButton((int)CupheadButton.Dash),
                player.input.actions.GetButton((int)CupheadButton.Lock),
                player.input.actions.GetButton((int)CupheadButton.Shoot),
                player.input.actions.GetButtonDown((int)CupheadButton.Super),
                pos, groundedStr, facing, true, shrunkStr);
        }

        private static void ReadPlayerMove(
            AbstractPlayerController player,
            LevelPlayerController groundPlayer,
            PlanePlayerController planePlayer,
            out int moveX,
            out int moveY)
        {
            if (planePlayer != null)
            {
                float ax = player.input.actions.GetAxis(0);
                float ay = player.input.actions.GetAxis(1);
                moveX = ax > 0.35f ? 1 : (ax < -0.35f ? -1 : 0);
                moveY = ay > 0.35f ? 1 : (ay < -0.35f ? -1 : 0);
            }
            else
            {
                bool duckMod = groundPlayer != null && groundPlayer.motor != null
                    && groundPlayer.motor.Grounded && !groundPlayer.motor.Locked && !groundPlayer.motor.IsUsingSuperOrEx;
                moveX = player.input.GetAxisInt(PlayerInput.Axis.X);
                moveY = groundPlayer != null
                    ? player.input.GetAxisInt(PlayerInput.Axis.Y, true, duckMod)
                    : player.input.GetAxisInt(PlayerInput.Axis.Y);
            }
        }

        private void CapturePreTick(AbstractPlayerController player)
        {
            if (Level.Current == null || !Level.Current.Started || player == null)
            {
                pendingInput.valid = false;
                return;
            }
            if (player.id != PlayerId.PlayerOne || player.input == null || player.input.actions == null)
            {
                pendingInput.valid = false;
                return;
            }
            if (recordedLevel != null && !object.ReferenceEquals(Level.Current, recordedLevel))
            {
                ResetForLevelTransition("level_changed_fixed");
            }
            if (cfgAutoRecord.Value && !autoRecordedThisLevel && !recording)
            {
                autoRecordedThisLevel = true;
                StartRecording();
            }
            if (!recording)
            {
                pendingInput.valid = false;
                return;
            }

            float dt = CupheadTime.FixedDelta;
            if (dt <= 0f)
            {
                pendingInput.valid = false;
                return;
            }

            Vector3 pos = player.transform.position;
            var groundPlayer = player as LevelPlayerController;
            var planePlayer = player as PlanePlayerController;

            if (frameIndex == 0)
            {
                hasPreTarget = false;
                if (planePlayer != null && planePlayer.motor != null)
                {
                    Vector2 targetPos = Traverse.Create(planePlayer.motor).Field("pos").GetValue<Vector2>();
                    hasPreTarget = true;
                    preTargetX = targetPos.x;
                    preTargetY = targetPos.y;
                }
            }

            ReadPlayerMove(player, groundPlayer, planePlayer, out int moveX, out int moveY);

            pendingInput = new PreTickInput
            {
                valid = true,
                dt = dt,
                moveX = moveX,
                moveY = moveY,
                jumpPressed = player.input.actions.GetButtonDown((int)CupheadButton.Jump),
                jumpHeld = player.input.actions.GetButton((int)CupheadButton.Jump),
                dashPressed = player.input.actions.GetButtonDown((int)CupheadButton.Dash),
                dashHeld = player.input.actions.GetButton((int)CupheadButton.Dash),
                lockHeld = player.input.actions.GetButton((int)CupheadButton.Lock),
                shootHeld = player.input.actions.GetButton((int)CupheadButton.Shoot),
                exPressed = player.input.actions.GetButtonDown((int)CupheadButton.Super),
                preX = pos.x,
                preY = pos.y,
            };
        }

        private void CapturePostTick(AbstractPlayerController player, string groundedStr, int facing, string shrunkStr)
        {
            if (!recording || !pendingInput.valid || writer == null || player == null)
            {
                return;
            }

            if (frameIndex == 0)
            {
                WriteHeader(player, pendingInput.preX, pendingInput.preY);
            }

            WriteFrameRow(
                player,
                pendingInput.dt,
                pendingInput.moveX,
                pendingInput.moveY,
                pendingInput.jumpPressed,
                pendingInput.jumpHeld,
                pendingInput.dashPressed,
                pendingInput.dashHeld,
                pendingInput.lockHeld,
                pendingInput.shootHeld,
                pendingInput.exPressed,
                player.transform.position,
                groundedStr,
                facing,
                false,
                shrunkStr);

            pendingInput.valid = false;
        }

        private void WriteFrameRow(
            AbstractPlayerController player,
            float dt,
            int moveX,
            int moveY,
            bool jumpPressed,
            bool jumpHeld,
            bool dashPressed,
            bool dashHeld,
            bool lockHeld,
            bool shootHeld,
            bool exPressed,
            Vector3 pos,
            string groundedStr,
            int facing,
            bool isPausedTick,
            string shrunkStr)
        {
            if (writer == null) return;
            if (frameIndex == 0 && isPausedTick)
            {
                WriteHeader(player, pos.x, pos.y);
            }

            int hp = player.stats != null ? player.stats.Health : 3;
            string bossHpStr = "-";
            if (Level.Current != null && Level.Current.timeline != null)
            {
                float bossHp = Mathf.Max(0f, Level.Current.timeline.health - Level.Current.timeline.damage);
                bossHpStr = bossHp.ToString("G9", CultureInfo.InvariantCulture);
            }

            bool parryHit = pendingParryHit;
            pendingParryHit = false;
            string pBox = ReadPlayerBox(player);
            string bBox = ReadBossBox();
            string meterStr = player.stats != null
                ? player.stats.SuperMeter.ToString("G9", CultureInfo.InvariantCulture)
                : "-";

            writer.WriteLine(string.Format(
                CultureInfo.InvariantCulture,
                "{0},{1:G9},{2},{3},{4},{5},{6},{7},{8},{9},{10},{11:G9},{12:G9},{13},{14},{15},{16},{17},{18},{19},{20},{21},{22}",
                frameIndex,
                dt,
                moveX,
                moveY,
                jumpPressed ? 1 : 0,
                jumpHeld ? 1 : 0,
                dashPressed ? 1 : 0,
                dashHeld ? 1 : 0,
                lockHeld ? 1 : 0,
                shootHeld ? 1 : 0,
                exPressed ? 1 : 0,
                pos.x,
                pos.y,
                groundedStr,
                facing,
                hp,
                bossHpStr,
                parryHit ? 1 : 0,
                isPausedTick ? 1 : 0,
                shrunkStr,
                pBox,
                bBox,
                meterStr
            ));

            avCapture.OnFrame(frameIndex);
            shotCapture.OnFrame(frameIndex);
            bossCapture.OnFrame(frameIndex);
            frameCapture.UpdateSettings(
                cfgCaptureScreenshots.Value,
                cfgScreenshotEvery.Value,
                cfgScreenshotFrames.Value);
            frameCapture.OnFrame(frameIndex);
            frameIndex++;
            evCapture.Record(isPausedTick ? "tick_paused" : "tick", frameIndex, player);
            elapsed += dt;
            if (elapsed >= cfgMaxSeconds.Value)
            {
                StopRecording("max_seconds");
            }
        }

        private static string ReadPlayerBox(AbstractPlayerController player)
        {
            if (player == null) return "-";
            BoxCollider2D box = player.GetComponent<BoxCollider2D>();
            if (box == null) return "-";
            Transform t = box.transform;
            Vector3 pos = t.position;
            Vector3 scale = t.lossyScale;
            float cx = pos.x + box.offset.x * scale.x;
            float cy = pos.y + box.offset.y * scale.y;
            float hw = box.size.x * 0.5f * Mathf.Abs(scale.x);
            float hh = box.size.y * 0.5f * Mathf.Abs(scale.y);
            return string.Format(
                CultureInfo.InvariantCulture,
                "{0};{1:G9};{2:G9};{3:G9};{4:G9}",
                box.enabled ? 1 : 0, cx, cy, hw, hh);
        }

        private string ReadBossBox()
        {
            if (cachedEnemyReceivers == null || receiverRefreshCountdown <= 0)
            {
                cachedEnemyReceivers = UnityEngine.Object.FindObjectsOfType<DamageReceiver>();
                receiverRefreshCountdown = 15;
            }
            else
            {
                receiverRefreshCountdown--;
            }
            if (cachedEnemyReceivers == null || cachedEnemyReceivers.Length == 0)
            {
                return "off";
            }

            float bestArea = -1f;
            Bounds bestBounds = default(Bounds);
            for (int i = 0; i < cachedEnemyReceivers.Length; i++)
            {
                DamageReceiver dr = cachedEnemyReceivers[i];
                if (dr == null || !dr.enabled || !dr.gameObject.activeInHierarchy || dr.type != DamageReceiver.Type.Enemy)
                {
                    continue;
                }
                Collider2D col = dr.GetComponent<Collider2D>();
                if (col == null)
                {
                    col = dr.GetComponentInChildren<Collider2D>();
                }
                if (col == null || !col.enabled || !col.gameObject.activeInHierarchy)
                {
                    continue;
                }
                Bounds b = col.bounds;
                float area = b.extents.x * b.extents.y;
                if (area > 0f && area > bestArea)
                {
                    bestArea = area;
                    bestBounds = b;
                }
            }
            if (bestArea <= 0f)
            {
                return "off";
            }
            return string.Format(
                CultureInfo.InvariantCulture,
                "{0:G9};{1:G9};{2:G9};{3:G9}",
                bestBounds.center.x, bestBounds.center.y, bestBounds.extents.x, bestBounds.extents.y);
        }

        private void OnDestroy()
        {
            StopRecording("plugin_destroy");
        }

        internal void RecordPlayerEvent(string evt, AbstractPlayerController player)
        {
            if (!recording || player == null || player.id != PlayerId.PlayerOne)
            {
                return;
            }
            evCapture.Record(evt, frameIndex, player);
        }

        internal void RecordShotEvent(string kind, string value, AbstractPlayerController player)
        {
            if (!recording || player == null || player.id != PlayerId.PlayerOne) return;
            shotCapture.Event(frameIndex, kind, value);
        }

        internal void RecordShotHit(float dmg, GameObject hit)
        {
            if (!recording || dmg <= 0f) return;
            bossCapture.Hit(frameIndex, hit, dmg);
            shotCapture.Event(frameIndex, "H", dmg.ToString("G9", CultureInfo.InvariantCulture));
        }

        private static class MotorPatches
        {
            // Cortes directos en transiciones de nivel (no depender solo de Update()).
            [HarmonyPrefix]
            [HarmonyPatch(typeof(SceneLoader), "ReloadLevel")]
            private static void SceneReloadPrefix()
            {
                if (instance != null)
                {
                    instance.ResetForLevelTransition("reload");
                }
            }

            [HarmonyPrefix]
            [HarmonyPatch(typeof(Level), "OnDestroy")]
            private static void LevelDestroyPrefix(Level __instance)
            {
                if (instance != null && (object.ReferenceEquals(instance.recordedLevel, __instance) || object.ReferenceEquals(Level.Current, __instance)))
                {
                    instance.ResetForLevelTransition("level_destroy");
                }
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(Level), "_OnLevelStart")]
            private static void LevelStartPostfix(Level __instance)
            {
                if (instance != null && (instance.recording || (instance.recordedLevel != null && !object.ReferenceEquals(instance.recordedLevel, __instance))))
                {
                    instance.ResetForLevelTransition("level_start");
                }
            }

            // ShotCapture: disparos, EX, dano, carga y cambio de arma.
            [HarmonyPostfix]
            [HarmonyPatch(typeof(LevelPlayerWeaponManager), "TriggerWeaponFire")]
            private static void ShotFirePostfix(LevelPlayerWeaponManager __instance)
            {
                if (instance == null || __instance == null) return;
                var w = __instance.CurrentWeapon;
                instance.RecordShotEvent("F", w != null ? w.id.ToString() : "?", __instance.player);
            }

            [HarmonyPrefix]
            [HarmonyPatch(typeof(LevelPlayerWeaponManager), "FireEx")]
            private static void ShotExPrefix(LevelPlayerWeaponManager __instance)
            {
                if (instance == null || __instance == null) return;
                var w = __instance.CurrentWeapon;
                instance.RecordShotEvent("X", w != null ? w.id.ToString() : "?", __instance.player);
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(LevelPlayerWeaponManager), "SwitchWeapon")]
            private static void ShotSwitchPostfix(LevelPlayerWeaponManager __instance, Weapon weapon)
            {
                if (instance != null && __instance != null) instance.RecordShotEvent("W", weapon.ToString(), __instance.player);
            }

            [HarmonyPrefix]
            [HarmonyPatch(typeof(WeaponCharge), "fireBasic")]
            private static void ShotChargePrefix(WeaponCharge __instance)
            {
                if (instance == null || __instance == null) return;
                bool full = Traverse.Create(__instance).Field("fullyCharged").GetValue<bool>();
                var pl = Traverse.Create(__instance).Field("player").GetValue<LevelPlayerController>();
                instance.RecordShotEvent("C", full ? "1" : "0", pl);
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(DamageDealer), "DealDamage", new[] { typeof(GameObject) })]
            private static void ShotHitPostfix(GameObject hit, float __result)
            {
                if (instance == null || hit == null || __result <= 0f) return;
                var dr = hit.GetComponent<DamageReceiver>();
                var drc = hit.GetComponent<DamageReceiverChild>();
                bool enemy = (dr != null && dr.type == DamageReceiver.Type.Enemy) || drc != null;
                if (enemy) instance.RecordShotHit(__result, hit);
            }

            // Eventos reales del EX (EvCapture): StartEx en el FixedUpdate del WeaponManager, FireEx desde el
            // evento de animacion _WeaponFireEx (antes de BeginEx = proyectil), OnExFired en el motor y EndEx.
            [HarmonyPostfix]
            [HarmonyPatch(typeof(LevelPlayerWeaponManager), "StartEx")]
            private static void ExStartPostfix(LevelPlayerWeaponManager __instance)
            {
                if (instance != null && __instance != null) instance.RecordPlayerEvent("ex_start", __instance.player);
            }

            [HarmonyPrefix]
            [HarmonyPatch(typeof(LevelPlayerWeaponManager), "FireEx")]
            private static void ExFirePrefix(LevelPlayerWeaponManager __instance)
            {
                if (instance != null && __instance != null) instance.RecordPlayerEvent("ex_fire", __instance.player);
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(LevelPlayerWeaponManager), "EndEx")]
            private static void ExEndPostfix(LevelPlayerWeaponManager __instance)
            {
                if (instance != null && __instance != null) instance.RecordPlayerEvent("ex_end", __instance.player);
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(LevelPlayerMotor), "OnExFired")]
            private static void MotorExFiredPostfix(LevelPlayerMotor __instance)
            {
                if (instance != null && __instance != null) instance.RecordPlayerEvent("motor_ex_fired", __instance.player);
            }

            [HarmonyPrefix]
            [HarmonyPatch(typeof(LevelPlayerMotor), "FixedUpdate")]
            private static void LevelMotorPrefix(LevelPlayerMotor __instance)
            {
                if (instance != null && __instance != null)
                {
                    instance.CapturePreTick(__instance.GetComponent<AbstractPlayerController>());
                }
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(LevelPlayerMotor), "FixedUpdate")]
            private static void LevelMotorPostfix(LevelPlayerMotor __instance)
            {
                if (instance != null && __instance != null)
                {
                    int facing = __instance.TrueLookDirection.x < 0 ? -1 : 1;
                    instance.CapturePostTick(
                        __instance.GetComponent<AbstractPlayerController>(),
                        __instance.Grounded ? "1" : "0",
                        facing,
                        "-");
                }
            }

            [HarmonyPrefix]
            [HarmonyPatch(typeof(PlanePlayerMotor), "FixedUpdate")]
            private static void PlaneMotorPrefix(PlanePlayerMotor __instance)
            {
                if (instance != null && __instance != null)
                {
                    instance.CapturePreTick(__instance.GetComponent<AbstractPlayerController>());
                }
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(PlanePlayerMotor), "FixedUpdate")]
            private static void PlaneMotorPostfix(PlanePlayerMotor __instance)
            {
                if (instance != null && __instance != null)
                {
                    var p = __instance.GetComponent<AbstractPlayerController>();
                    var plane = p as PlanePlayerController;
                    int facing = (p != null && p.transform.localScale.x < 0f) ? -1 : 1;
                    string shrunkStr = plane != null ? (plane.Shrunk ? "1" : "0") : "-";
                    instance.CapturePostTick(p, "-", facing, shrunkStr);
                }
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(AbstractParryEffect), "OnPaused")]
            private static void ParryOnPaused()
            {
                if (instance != null)
                {
                    instance.parryPauseActive = true;
                    if (!instance.parryEmittedThisPause)
                    {
                        instance.pendingParryHit = true;
                        instance.parryEmittedThisPause = true;
                    }
                }
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(PauseManager), "Unpause")]
            private static void OnUnpause()
            {
                if (instance != null)
                {
                    instance.parryPauseActive = false;
                    instance.parryEmittedThisPause = false;
                }
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(PlanePlayerParryController), "OnParrySuccess")]
            private static void PlaneParrySuccess()
            {
                if (instance != null && !instance.parryPauseActive && !instance.parryEmittedThisPause)
                {
                    instance.pendingParryHit = true;
                }
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(AudioManager), "Play", new[] { typeof(string) })]
            private static void OnAudioPlay(string key)
            {
                if (instance != null && instance.recording)
                {
                    instance.avCapture.RecordSfx("+", key);
                }
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(AudioManager), "PlayLoop", new[] { typeof(string) })]
            private static void OnAudioPlayLoop(string key)
            {
                if (instance != null && instance.recording)
                {
                    instance.avCapture.RecordSfx("+L:", key);
                }
            }

            [HarmonyPostfix]
            [HarmonyPatch(typeof(AudioManager), "Stop", new[] { typeof(string) })]
            private static void OnAudioStop(string key)
            {
                if (instance != null && instance.recording)
                {
                    instance.avCapture.RecordSfx("-", key);
                }
            }
        }
    }
}
