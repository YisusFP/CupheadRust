// Drop-in Unity MonoBehaviour para grabar trazas Golden Master frame a frame.
// Copia este archivo a:
//   G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets\Scripts\Debug\GoldenMasterRecorder.cs
// y agregalo a un GameObject en la escena que quieras probar (ej. veggies, slime, devil, flying_blimp).
// Al entrar en Play y empezar la pelea (tras WALLOP!), graba un CSV en Application.dataPath/../golden_trace.csv.

using System;
using System.Globalization;
using System.IO;
using System.Text;
using UnityEngine;

[DefaultExecutionOrder(1000)]
public class GoldenMasterRecorder : MonoBehaviour
{
    public string outputFileName = "golden_trace.csv";
    public float maxSeconds = 15f;
    public bool recordBossHp = false;

    private StreamWriter writer;
    private AbstractPlayerController player;
    private LevelPlayerController groundPlayer;
    private PlanePlayerController planePlayer;
    private int frameIndex;
    private float elapsed;
    private bool started;
    private bool finished;

    private string MapLevelId(Levels lvl)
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

    private void StartHeader()
    {
        string path = Path.Combine(Directory.GetParent(Application.dataPath).FullName, outputFileName);
        writer = new StreamWriter(path, false, Encoding.UTF8);

        string levelName = Level.Current != null ? MapLevelId(Level.Current.CurrentLevel) : "veggies";
        int groundY = Level.Current != null ? Level.Current.Ground : -250;
        Vector3 pos = player.transform.position;

        writer.WriteLine("# level=" + levelName);
        writer.WriteLine("# seed=0x12345678");
        writer.WriteLine("# start_x=" + pos.x.ToString("G9", CultureInfo.InvariantCulture));
        writer.WriteLine("# start_y=" + pos.y.ToString("G9", CultureInfo.InvariantCulture));
        writer.WriteLine("# ground_y=" + groundY.ToString(CultureInfo.InvariantCulture));
        writer.WriteLine("# eps=0.05");
        writer.WriteLine("# check_boss=" + (recordBossHp ? "1" : "0"));
        writer.WriteLine("frame,dt,move_x,move_y,jump_pressed,jump_held,dash_pressed,dash_held,lock_held,shoot_held,ex_pressed,x,y,grounded,facing,hp,boss_hp");
    }

    private void FixedUpdate()
    {
        if (finished || Level.Current == null || !Level.Current.Started)
        {
            return;
        }

        if (player == null)
        {
            player = PlayerManager.GetPlayer<AbstractPlayerController>(PlayerId.PlayerOne);
            if (player == null) return;
            groundPlayer = player as LevelPlayerController;
            planePlayer = player as PlanePlayerController;
        }

        if (!started)
        {
            started = true;
            StartHeader();
            return; // Empezar a registrar ticks desde el siguiente FixedUpdate
        }

        float dt = CupheadTime.FixedDelta;
        if (dt <= 0f) return;

        int moveX = player.input.GetAxisInt(PlayerInput.Axis.X);
        int moveY = player.input.GetAxisInt(PlayerInput.Axis.Y);
        bool jumpPressed = player.input.actions.GetButtonDown((int)CupheadButton.Jump);
        bool jumpHeld = player.input.actions.GetButton((int)CupheadButton.Jump);
        bool dashPressed = player.input.actions.GetButtonDown((int)CupheadButton.Dash);
        bool dashHeld = player.input.actions.GetButton((int)CupheadButton.Dash);
        bool lockHeld = player.input.actions.GetButton((int)CupheadButton.Lock);
        bool shootHeld = player.input.actions.GetButton((int)CupheadButton.Shoot);
        bool exPressed = player.input.actions.GetButtonDown((int)CupheadButton.Super);

        Vector3 pos = player.transform.position;
        string groundedStr = groundPlayer != null ? (groundPlayer.motor.Grounded ? "1" : "0") : "-";
        int facing = player.transform.localScale.x < 0f ? -1 : 1;
        int hp = player.stats != null ? player.stats.Health : 3;

        string bossHpStr = "-";
        if (recordBossHp && Level.Current.timeline != null)
        {
            float bossHp = Mathf.Max(0f, Level.Current.timeline.health - Level.Current.timeline.damage);
            bossHpStr = bossHp.ToString("G9", CultureInfo.InvariantCulture);
        }

        writer.WriteLine(string.Format(
            CultureInfo.InvariantCulture,
            "{0},{1:G9},{2},{3},{4},{5},{6},{7},{8},{9},{10},{11:G9},{12:G9},{13},{14},{15},{16}",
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
            bossHpStr
        ));

        frameIndex++;
        elapsed += dt;
        if (elapsed >= maxSeconds)
        {
            Finish();
        }
    }

    private void Finish()
    {
        if (finished) return;
        finished = true;
        if (writer != null)
        {
            writer.Flush();
            writer.Close();
            writer = null;
        }
        Debug.Log("[GoldenMasterRecorder] Traza guardada (" + frameIndex + " frames).");
    }

    private void OnDestroy()
    {
        Finish();
    }
}
