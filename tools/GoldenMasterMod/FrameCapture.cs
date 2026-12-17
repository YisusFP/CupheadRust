using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Text;
using System.Threading;
using UnityEngine;

namespace GoldenMasterMod
{
    internal sealed class FrameCapture
    {
        private struct SaveJob
        {
            public string path;
            public byte[] data;
        }

        private readonly object queueLock = new object();
        private readonly Queue<SaveJob> saveQueue = new Queue<SaveJob>();
        private readonly HashSet<int> exactFrames = new HashSet<int>();
        private readonly List<int[]> frameRanges = new List<int[]>();
        private Thread workerThread;
        private volatile bool workerRunning;

        private string framesDir;
        private StreamWriter indexWriter;
        private int everyN;
        private bool enabled;
        private string lastSpec;
        private int pendingFrame = -1;
        private bool manualRequested;
        private int capturedCount;

        public bool HasPendingFrame => pendingFrame >= 0;
        public int CapturedCount => capturedCount;

        public void Start(string csvPath, bool enableAuto, int everyFrames, string frameSpec)
        {
            Stop();

            enabled = enableAuto;
            everyN = everyFrames;
            lastSpec = null;
            pendingFrame = -1;
            manualRequested = false;
            capturedCount = 0;
            ParseFrameSpec(frameSpec);

            string baseNoExt = Path.ChangeExtension(csvPath, null);
            framesDir = baseNoExt + "_frames";

            if (enabled)
            {
                EnsureInitialized();
            }
        }

        public void UpdateSettings(bool enableAuto, int everyFrames, string frameSpec)
        {
            enabled = enableAuto;
            everyN = everyFrames;
            if (frameSpec != lastSpec)
            {
                ParseFrameSpec(frameSpec);
            }
        }

        public void RequestManualShot()
        {
            manualRequested = true;
        }

        public void OnFrame(int frameIndex)
        {
            bool manual = manualRequested;
            if (manual)
            {
                manualRequested = false;
            }
            if (!manual && !ShouldAutoCapture(frameIndex))
            {
                return;
            }
            pendingFrame = frameIndex;
        }

        public void CaptureEndOfFrame()
        {
            int frame = pendingFrame;
            if (frame < 0)
            {
                return;
            }
            pendingFrame = -1;

            try
            {
                EnsureInitialized();
                int w = Screen.width;
                int h = Screen.height;
                if (w <= 0 || h <= 0)
                {
                    return;
                }
                // El backbuffer DX11 de Cuphead deja alfa=0; RGB24 evita PNGs totalmente transparentes/negros.
                Texture2D tex = new Texture2D(w, h, TextureFormat.RGB24, false);
                tex.ReadPixels(new Rect(0, 0, w, h), 0, 0, false);
                tex.Apply(false);
                byte[] png = ImageConversion.EncodeToPNG(tex);
                UnityEngine.Object.Destroy(tex);

                if (png == null || png.Length == 0)
                {
                    return;
                }

                string fileName = string.Format(CultureInfo.InvariantCulture, "f{0:D5}.png", frame);
                string fullPath = Path.Combine(framesDir, fileName);
                EnqueueSave(fullPath, png);

                if (indexWriter != null)
                {
                    indexWriter.WriteLine(string.Format(
                        CultureInfo.InvariantCulture,
                        "{0},{1},{2},{3}",
                        frame, w, h, fileName));
                }
                capturedCount++;
            }
            catch (Exception ex)
            {
                Debug.LogError("[GoldenMasterMod] Error capturando frame " + frame + ": " + ex);
            }
        }

        public void Stop()
        {
            pendingFrame = -1;
            manualRequested = false;

            if (workerThread != null)
            {
                workerRunning = false;
                if (!workerThread.Join(3000))
                {
                    workerThread.Abort();
                }
                workerThread = null;
            }

            FlushRemainingQueue();

            if (indexWriter != null)
            {
                indexWriter.Flush();
                indexWriter.Close();
                indexWriter = null;
            }
        }

        private bool ShouldAutoCapture(int frameIndex)
        {
            if (!enabled)
            {
                return false;
            }
            if (exactFrames.Contains(frameIndex))
            {
                return true;
            }
            for (int i = 0; i < frameRanges.Count; i++)
            {
                int[] r = frameRanges[i];
                if (frameIndex >= r[0] && frameIndex <= r[1])
                {
                    return everyN <= 1 || ((frameIndex - r[0]) % everyN == 0);
                }
            }
            if (exactFrames.Count == 0 && frameRanges.Count == 0 && everyN > 0)
            {
                return frameIndex % everyN == 0;
            }
            return false;
        }

        private void EnsureInitialized()
        {
            if (!string.IsNullOrEmpty(framesDir) && !Directory.Exists(framesDir))
            {
                Directory.CreateDirectory(framesDir);
            }
            if (indexWriter == null && !string.IsNullOrEmpty(framesDir))
            {
                string indexPath = Path.Combine(framesDir, "frames.csv");
                indexWriter = new StreamWriter(indexPath, false, new UTF8Encoding(false));
                indexWriter.WriteLine("frame,width,height,file");
            }
            if (workerThread == null)
            {
                workerRunning = true;
                workerThread = new Thread(SaveWorkerLoop)
                {
                    IsBackground = true,
                    Name = "GoldenMasterFrameWriter"
                };
                workerThread.Start();
            }
        }

        private void EnqueueSave(string path, byte[] data)
        {
            lock (queueLock)
            {
                saveQueue.Enqueue(new SaveJob { path = path, data = data });
            }
        }

        private void SaveWorkerLoop()
        {
            while (workerRunning)
            {
                SaveJob job;
                bool hasJob = false;
                lock (queueLock)
                {
                    if (saveQueue.Count > 0)
                    {
                        job = saveQueue.Dequeue();
                        hasJob = true;
                    }
                    else
                    {
                        job = default(SaveJob);
                    }
                }
                if (hasJob)
                {
                    try
                    {
                        File.WriteAllBytes(job.path, job.data);
                    }
                    catch (Exception ex)
                    {
                        Debug.LogError("[GoldenMasterMod] Error guardando PNG " + job.path + ": " + ex);
                    }
                }
                else
                {
                    Thread.Sleep(5);
                }
            }
        }

        private void FlushRemainingQueue()
        {
            while (true)
            {
                SaveJob job;
                lock (queueLock)
                {
                    if (saveQueue.Count == 0)
                    {
                        break;
                    }
                    job = saveQueue.Dequeue();
                }
                try
                {
                    File.WriteAllBytes(job.path, job.data);
                }
                catch (Exception ex)
                {
                    Debug.LogError("[GoldenMasterMod] Error guardando PNG pendiente " + job.path + ": " + ex);
                }
            }
        }

        private void ParseFrameSpec(string spec)
        {
            lastSpec = spec;
            exactFrames.Clear();
            frameRanges.Clear();
            if (string.IsNullOrEmpty(spec))
            {
                return;
            }
            string[] parts = spec.Split(new[] { ',', ';', ' ' }, StringSplitOptions.RemoveEmptyEntries);
            for (int i = 0; i < parts.Length; i++)
            {
                string tok = parts[i].Trim();
                int dash = tok.IndexOf('-');
                if (dash > 0)
                {
                    int a, b;
                    if (int.TryParse(tok.Substring(0, dash), NumberStyles.Integer, CultureInfo.InvariantCulture, out a)
                        && int.TryParse(tok.Substring(dash + 1), NumberStyles.Integer, CultureInfo.InvariantCulture, out b))
                    {
                        if (b < a) { int t = a; a = b; b = t; }
                        frameRanges.Add(new[] { a, b });
                    }
                }
                else
                {
                    int f;
                    if (int.TryParse(tok, NumberStyles.Integer, CultureInfo.InvariantCulture, out f) && f >= 0)
                    {
                        exactFrames.Add(f);
                    }
                }
            }
        }
    }
}
