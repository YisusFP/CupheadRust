using System.Globalization;
using System.IO;
using System.Text;
using UnityEngine;

namespace GoldenMasterMod
{
    /// Eventos del jugador que no se ven en el CSV del motor (<traza>_ev.csv).
    /// next_row = indice de la siguiente fila del CSV: el evento ocurrio despues de la fila next_row-1.
    /// "tick" se escribe en cada fila del motor para relacionar FixedUpdate con los cuadros de Update.
    /// El Animator del jugador usa m_UpdateMode 0 (Normal): _WeaponFireEx llega en Update con deltaTime real.
    public class EvCapture
    {
        private StreamWriter writer;

        public void Start(string csvPath)
        {
            string dir = Path.GetDirectoryName(csvPath);
            string stem = Path.GetFileNameWithoutExtension(csvPath);
            writer = new StreamWriter(Path.Combine(dir, stem + "_ev.csv"), false, new UTF8Encoding(false));
            writer.WriteLine("# GoldenMasterMod EvCapture v1");
            writer.WriteLine("# next_row: fila del CSV que sigue al evento; in_fixed: Time.inFixedTimeStep");
            writer.WriteLine("event,next_row,frame_count,in_fixed,time,fixed_time,delta_time,anim_hash,anim_norm,anim_len,update_mode");
        }

        public void Stop()
        {
            if (writer != null)
            {
                writer.Flush();
                writer.Close();
                writer = null;
            }
        }

        public void Record(string evt, int nextRow, AbstractPlayerController player)
        {
            if (writer == null) return;
            int hash = 0;
            float norm = -1f, len = -1f;
            int mode = -1;
            Animator anim = player != null ? player.animator : null;
            if (anim != null)
            {
                AnimatorStateInfo st = anim.GetCurrentAnimatorStateInfo(0);
                hash = st.fullPathHash;
                norm = st.normalizedTime;
                len = st.length;
                mode = (int)anim.updateMode;
            }
            writer.WriteLine(string.Format(
                CultureInfo.InvariantCulture,
                "{0},{1},{2},{3},{4:G9},{5:G9},{6:G9},{7},{8:G9},{9:G9},{10}",
                evt, nextRow, Time.frameCount, Time.inFixedTimeStep ? 1 : 0,
                Time.time, Time.fixedTime, Time.deltaTime, hash, norm, len, mode));
        }
    }
}
