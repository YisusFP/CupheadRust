using System;
using System.Collections.Generic;
using System.Reflection;
using System.Globalization;
using System.IO;
using System.Text;
using UnityEngine;

namespace GoldenMasterMod
{
    /// Proyectiles del jugador 1 (<traza>_shots.csv), para validar armas y EX en CupheadRust.
    /// Filas:
    ///   S = estado de cada proyectil vivo tras el FixedUpdate del motor (una por proyectil y cuadro)
    ///   F = disparo (TriggerWeaponFire), value = arma actual
    ///   X = EX disparado (FireEx), value = arma actual
    ///   H = dano hecho a un enemigo (DamageDealer.DealDamage > 0), value = dano
    ///   C = disparo del Charge, value = 1 si iba cargado
    ///   W = cambio de arma, value = arma nueva
    ///   R = UnityEngine.Random cambio en este cuadro (alguien pidio un numero), value = estado nuevo
    ///   P = estado/patron del jefe cambio, value = stateIndex;stateName;patternIndex;patron
    /// En S, la columna owner dice de quien es la bala (PlayerOne = tuya, None = del jefe/enemigos).
    /// frame = fila del CSV principal en la que se vio (S) o la siguiente fila (eventos).
    public class ShotCapture
    {
        private StreamWriter writer;
        private readonly HashSet<int> seen = new HashSet<int>();
        private string lastRng;
        private string lastBoss;

        public void Start(string csvPath)
        {
            string dir = Path.GetDirectoryName(csvPath);
            string stem = Path.GetFileNameWithoutExtension(csvPath);
            writer = new StreamWriter(Path.Combine(dir, stem + "_shots.csv"), false, new UTF8Encoding(false));
            writer.WriteLine("# GoldenMasterMod ShotCapture v1");
            string rng = "?";
            try { rng = JsonUtility.ToJson(UnityEngine.Random.state).Replace(",", ";"); } catch { }
            writer.WriteLine("# unity_random_state=" + rng);
            writer.WriteLine("frame,kind,id,type,x,y,rot,scale_x,dead,source,value,owner");
            lastRng = null;
            lastBoss = null;
            seen.Clear();
        }

        public void Stop()
        {
            if (writer == null) return;
            writer.Flush();
            writer.Close();
            writer = null;
        }

        public bool Active { get { return writer != null; } }

        public void OnFrame(int frame)
        {
            if (writer == null) return;
            AbstractProjectile[] all = UnityEngine.Object.FindObjectsOfType<AbstractProjectile>();
            for (int i = 0; i < all.Length; i++)
            {
                AbstractProjectile p = all[i];
                if (p == null) continue;
                Transform t = p.transform;
                int id = p.GetInstanceID();
                string type = p.name.Replace("(Clone)", "").Replace(",", "_").Trim();
                if (seen.Add(id)) type += "*"; // primer cuadro en que aparece
                writer.WriteLine(string.Format(
                    CultureInfo.InvariantCulture,
                    "{0},S,{1},{2},{3:G9},{4:G9},{5:G9},{6:G9},{7},{8},,{9}",
                    frame, id, type, t.position.x, t.position.y, t.eulerAngles.z, t.localScale.x,
                    p.dead ? 1 : 0, p.DamageSource, p.PlayerId));
            }
            CaptureRng(frame);
            CaptureBoss(frame);
        }

        private void CaptureRng(int frame)
        {
            string rng;
            try { rng = JsonUtility.ToJson(UnityEngine.Random.state).Replace(",", ";"); } catch { return; }
            if (rng != lastRng)
            {
                if (lastRng != null) Event(frame, "R", rng);
                lastRng = rng;
            }
        }

        private static object GetMember(object o, string name)
        {
            for (Type t = o.GetType(); t != null; t = t.BaseType)
            {
                const BindingFlags F = BindingFlags.Instance | BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.DeclaredOnly;
                FieldInfo f = t.GetField(name, F);
                if (f != null) return f.GetValue(o);
                PropertyInfo pr = t.GetProperty(name, F);
                if (pr != null) return pr.GetValue(o, null);
            }
            return null;
        }

        /// Lee por reflexion Level.Current.properties (AbstractLevelProperties): stateIndex y el patron actual.
        private void CaptureBoss(int frame)
        {
            try
            {
                if (Level.Current == null) return;
                object props = GetMember(Level.Current, "properties");
                if (props == null) return;
                object idx = GetMember(props, "stateIndex");
                object st = GetMember(props, "CurrentState");
                string name = "?", pidx = "?", pat = "?";
                if (st != null)
                {
                    object n = GetMember(st, "stateName");
                    object pi = GetMember(st, "patternIndex");
                    Array pats = GetMember(st, "patterns") as Array;
                    if (n != null) name = n.ToString();
                    if (pi != null) pidx = pi.ToString();
                    if (pats != null && pi is int && (int)pi >= 0 && (int)pi < pats.Length) pat = pats.GetValue((int)pi).ToString();
                }
                string boss = (idx ?? "?") + ";" + name + ";" + pidx + ";" + pat;
                if (boss != lastBoss)
                {
                    Event(frame, "P", boss);
                    lastBoss = boss;
                }
            }
            catch { }
        }

        public void Event(int frame, string kind, string value)
        {
            if (writer == null) return;
            writer.WriteLine(string.Format(CultureInfo.InvariantCulture, "{0},{1},,,,,,,,,{2},", frame, kind, value));
        }
    }
}
