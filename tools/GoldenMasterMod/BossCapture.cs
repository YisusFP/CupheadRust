using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Text;
using UnityEngine;

namespace GoldenMasterMod
{
    /// Estado de jefes, enemigos y escenario (<traza>_boss.csv). Una fila por objeto y cuadro:
    ///   B = parte danable (DamageReceiver Enemy o DamageReceiverChild): name=objeto;raiz, x,y = centro, a,b = medio ancho/alto
    ///   A = Animator de esa parte o su padre: name=objeto, a = fullPathHash, b = normalizedTime, info = clip actual
    ///   K = camara: x,y = posicion, a = zoom (orthographicSize)
    ///   L = plataforma (LevelPlatform): x,y = posicion, a,b = medio ancho/alto del collider, info = canFallThrough
    ///   H = dano recibido por una parte: name=objeto;raiz, a = dano
    /// Las listas se refrescan cada 30 cuadros (FindObjectsOfType es caro); en medio se reusan.
    public class BossCapture
    {
        private StreamWriter writer;
        private Collider2D[] parts = new Collider2D[0];
        private Animator[] anims = new Animator[0];
        private LevelPlatform[] platforms = new LevelPlatform[0];
        private int refresh;

        public void Start(string csvPath)
        {
            string dir = Path.GetDirectoryName(csvPath);
            string stem = Path.GetFileNameWithoutExtension(csvPath);
            writer = new StreamWriter(Path.Combine(dir, stem + "_boss.csv"), false, new UTF8Encoding(false));
            writer.WriteLine("# GoldenMasterMod BossCapture v1");
            writer.WriteLine("frame,kind,name,x,y,a,b,enabled,info");
            refresh = 0;
        }

        public void Stop()
        {
            if (writer == null) return;
            writer.Flush();
            writer.Close();
            writer = null;
        }

        private static string Clean(string s)
        {
            return s.Replace("(Clone)", "").Replace(",", "_").Replace(";", "_").Trim();
        }

        private static string PartName(GameObject go)
        {
            return Clean(go.name) + ";" + Clean(go.transform.root.name);
        }

        private void Refresh()
        {
            var cols = new List<Collider2D>();
            var an = new List<Animator>();
            foreach (DamageReceiver dr in Object.FindObjectsOfType<DamageReceiver>())
            {
                if (dr == null || dr.type != DamageReceiver.Type.Enemy) continue;
                cols.AddRange(dr.GetComponents<Collider2D>());
                Animator a = dr.GetComponentInParent<Animator>();
                if (a != null && !an.Contains(a)) an.Add(a);
                foreach (DamageReceiverChild c in dr.GetComponentsInChildren<DamageReceiverChild>())
                {
                    cols.AddRange(c.GetComponents<Collider2D>());
                    Animator ca = c.GetComponentInParent<Animator>();
                    if (ca != null && !an.Contains(ca)) an.Add(ca);
                }
            }
            parts = cols.ToArray();
            anims = an.ToArray();
            platforms = Object.FindObjectsOfType<LevelPlatform>();
        }

        private void Row(int frame, string kind, string name, float x, float y, float a, float b, bool en, string info)
        {
            writer.WriteLine(string.Format(CultureInfo.InvariantCulture,
                "{0},{1},{2},{3:G9},{4:G9},{5:G9},{6:G9},{7},{8}",
                frame, kind, name, x, y, a, b, en ? 1 : 0, info));
        }

        public void OnFrame(int frame)
        {
            if (writer == null) return;
            if (--refresh <= 0)
            {
                Refresh();
                refresh = 30;
            }
            CupheadLevelCamera cam = CupheadLevelCamera.Current;
            if (cam != null)
            {
                Camera c = cam.GetComponent<Camera>();
                Row(frame, "K", "camera", cam.transform.position.x, cam.transform.position.y,
                    c != null ? c.orthographicSize : 0f, 0f, true, "");
            }
            for (int i = 0; i < parts.Length; i++)
            {
                Collider2D col = parts[i];
                if (col == null || !col.gameObject.activeInHierarchy) continue;
                Bounds bb = col.bounds;
                Row(frame, "B", PartName(col.gameObject), bb.center.x, bb.center.y, bb.extents.x, bb.extents.y, col.enabled, col.GetType().Name);
            }
            for (int i = 0; i < anims.Length; i++)
            {
                Animator an = anims[i];
                if (an == null || !an.isActiveAndEnabled) continue;
                AnimatorStateInfo st = an.GetCurrentAnimatorStateInfo(0);
                string clip = "";
                AnimatorClipInfo[] ci = an.GetCurrentAnimatorClipInfo(0);
                if (ci != null && ci.Length > 0 && ci[0].clip != null) clip = Clean(ci[0].clip.name);
                Row(frame, "A", Clean(an.gameObject.name), an.transform.position.x, an.transform.position.y,
                    st.fullPathHash, st.normalizedTime, true, clip);
            }
            for (int i = 0; i < platforms.Length; i++)
            {
                LevelPlatform p = platforms[i];
                if (p == null || !p.gameObject.activeInHierarchy) continue;
                Collider2D pc = p.GetComponent<Collider2D>();
                Vector3 pos = p.transform.position;
                Vector3 ext = pc != null ? pc.bounds.extents : Vector3.zero;
                Row(frame, "L", Clean(p.name), pos.x, pos.y, ext.x, ext.y, pc != null && pc.enabled, p.canFallThrough ? "1" : "0");
            }
        }

        public void Hit(int frame, GameObject hit, float dmg)
        {
            if (writer == null || hit == null) return;
            Vector3 pos = hit.transform.position;
            Row(frame, "H", PartName(hit), pos.x, pos.y, dmg, 0f, true, "");
        }
    }
}
