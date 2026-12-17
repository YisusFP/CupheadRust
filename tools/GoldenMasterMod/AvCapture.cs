using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Text;
using UnityEngine;

namespace GoldenMasterMod
{
    internal sealed class AvCapture
    {
        private StreamWriter writer;
        private readonly List<string> pendingSfx = new List<string>(16);
        private SpriteRenderer[] cachedSprites;
        private Collider2D[] cachedColliders;
        private int refreshCountdown;
        private readonly StringBuilder sb = new StringBuilder(4096);

        public void Start(string csvPath)
        {
            Stop();
            string avPath = Path.ChangeExtension(csvPath, null) + "_av.jsonl";
            writer = new StreamWriter(avPath, false, new UTF8Encoding(false));
            pendingSfx.Clear();
            cachedSprites = null;
            cachedColliders = null;
            refreshCountdown = 0;
        }

        public void Stop()
        {
            pendingSfx.Clear();
            cachedSprites = null;
            cachedColliders = null;
            refreshCountdown = 0;
            if (writer != null)
            {
                writer.Flush();
                writer.Close();
                writer = null;
            }
        }

        public void RecordSfx(string prefix, string key)
        {
            if (writer == null || string.IsNullOrEmpty(key)) return;
            pendingSfx.Add(prefix + key);
        }

        public void OnFrame(int frameIndex)
        {
            if (writer == null) return;
            bool hasSfx = pendingSfx.Count > 0;
            bool snap = (frameIndex % 6 == 0) || hasSfx;
            if (!snap) return;

            if (cachedSprites == null || cachedColliders == null || refreshCountdown <= 0)
            {
                cachedSprites = UnityEngine.Object.FindObjectsOfType<SpriteRenderer>();
                cachedColliders = UnityEngine.Object.FindObjectsOfType<Collider2D>();
                refreshCountdown = 15;
            }
            else
            {
                refreshCountdown--;
            }

            sb.Length = 0;
            sb.Append("{\"f\":");
            sb.Append(frameIndex.ToString(CultureInfo.InvariantCulture));

            if (hasSfx)
            {
                sb.Append(",\"sfx\":[");
                for (int i = 0; i < pendingSfx.Count; i++)
                {
                    if (i > 0) sb.Append(',');
                    AppendJsonStr(sb, pendingSfx[i]);
                }
                sb.Append(']');
                pendingSfx.Clear();
            }

            if (frameIndex % 6 == 0 || frameIndex == 0)
            {
                AppendSprites(sb);
                AppendColliders(sb);
            }

            sb.Append('}');
            writer.WriteLine(sb.ToString());
        }

        private void AppendSprites(StringBuilder s)
        {
            s.Append(",\"sp\":[");
            bool first = true;
            if (cachedSprites != null)
            {
                for (int i = 0; i < cachedSprites.Length; i++)
                {
                    SpriteRenderer sr = cachedSprites[i];
                    if (sr == null || !sr.enabled || !sr.gameObject.activeInHierarchy || sr.sprite == null)
                        continue;
                    string layer = sr.sortingLayerName;
                    if (layer == "Background" || layer == "Foreground" || layer == "UI")
                        continue;
                    Bounds b = sr.bounds;
                    if (b.extents.x <= 0f || b.extents.y <= 0f)
                        continue;
                    if (!first) s.Append(',');
                    first = false;
                    s.Append("{\"o\":");
                    AppendJsonStr(s, HierarchyName(sr.transform));
                    s.Append(",\"s\":");
                    AppendJsonStr(s, sr.sprite.name);
                    s.Append(",\"l\":");
                    AppendJsonStr(s, layer);
                    s.Append(",\"fx\":");
                    s.Append(sr.flipX ? '1' : '0');
                    s.Append(",\"b\":[");
                    AppendFloat(s, b.center.x); s.Append(',');
                    AppendFloat(s, b.center.y); s.Append(',');
                    AppendFloat(s, b.extents.x); s.Append(',');
                    AppendFloat(s, b.extents.y);
                    s.Append("]}");
                }
            }
            s.Append(']');
        }

        private void AppendColliders(StringBuilder s)
        {
            s.Append(",\"bx\":[");
            bool first = true;
            if (cachedColliders != null)
            {
                for (int i = 0; i < cachedColliders.Length; i++)
                {
                    Collider2D col = cachedColliders[i];
                    if (col == null || !col.enabled || !col.gameObject.activeInHierarchy)
                        continue;
                    Bounds b = col.bounds;
                    if (b.extents.x <= 0f || b.extents.y <= 0f)
                        continue;
                    if (!first) s.Append(',');
                    first = false;
                    string shape = col is CircleCollider2D ? "C" : (col is BoxCollider2D ? "B" : "P");
                    s.Append("{\"o\":");
                    AppendJsonStr(s, HierarchyName(col.transform));
                    s.Append(",\"t\":");
                    AppendJsonStr(s, shape);
                    s.Append(",\"tag\":");
                    AppendJsonStr(s, col.tag);
                    s.Append(",\"b\":[");
                    AppendFloat(s, b.center.x); s.Append(',');
                    AppendFloat(s, b.center.y); s.Append(',');
                    AppendFloat(s, b.extents.x); s.Append(',');
                    AppendFloat(s, b.extents.y);
                    s.Append("]}");
                }
            }
            s.Append(']');
        }

        private static string HierarchyName(Transform t)
        {
            if (t == null) return "";
            if (t.parent != null)
                return t.parent.name + "/" + t.name;
            return t.name;
        }

        private static void AppendFloat(StringBuilder s, float v)
        {
            s.Append(v.ToString("0.##", CultureInfo.InvariantCulture));
        }

        private static void AppendJsonStr(StringBuilder s, string val)
        {
            s.Append('"');
            if (!string.IsNullOrEmpty(val))
            {
                for (int i = 0; i < val.Length; i++)
                {
                    char c = val[i];
                    if (c == '"' || c == '\\') s.Append('\\');
                    if (c >= 32) s.Append(c);
                }
            }
            s.Append('"');
        }
    }
}
