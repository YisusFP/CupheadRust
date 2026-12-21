"""Convert CupheadLive .crec raw RGB565 screen recordings to CSV + H.264 MP4 (or PNGs)."""
import csv
from pathlib import Path
import shutil
import struct
import subprocess
import sys

MAGIC = b'CREC'
HDR_FMT = '<4s3I'
HDR_SIZE = struct.calcsize(HDR_FMT)


def iter_frames(path):
    """Yield header (w, h, every) first, then (seq, start_us, skipped, rgb565_bytes)."""
    with Path(path).open('rb') as f:
        head = f.read(HDR_SIZE)
        if len(head) != HDR_SIZE:
            raise ValueError('Grabación incompleta (falta cabecera)')
        magic, w, h, every = struct.unpack(HDR_FMT, head)
        if magic != MAGIC or w != 480 or h != 272:
            raise ValueError(f'Formato CREC no válido: {magic!r} {w}x{h}')
        yield w, h, max(1, every)
        frame_bytes = w * h * 2
        while True:
            fh = f.read(HDR_SIZE)
            if not fh:
                break
            if len(fh) != HDR_SIZE:
                break
            seq, start_us, skipped, nbytes = struct.unpack('<4I', fh)
            if nbytes != frame_bytes:
                break
            raw = f.read(nbytes)
            if len(raw) != nbytes:
                break
            yield seq, start_us, skipped, raw


def convert(crec_path, out_mp4=None, fps=30, dump_png=False, keep_raw=False, ffmpeg=None):
    """Convert a .crec file to .csv timing log + H.264 .mp4 (960x544 crisp 2x).

    - every == 1 (debug): 1-to-1 exact frames (zero drops/duplicates) for frame stepping.
    - every >  1 (clip):  real-time CFR resampling using start_us deltas.
    """
    from PIL import Image

    crec_path = Path(crec_path)
    if out_mp4 is None:
        out_mp4 = crec_path.with_suffix('.mp4')
    else:
        out_mp4 = Path(out_mp4)
    out_mp4.parent.mkdir(parents=True, exist_ok=True)
    csv_path = out_mp4.with_suffix('.csv')
    png_dir = out_mp4.with_suffix('') if dump_png else None
    if png_dir:
        png_dir.mkdir(parents=True, exist_ok=True)

    it = iter_frames(crec_path)
    w, h, every = next(it)
    is_debug = every == 1

    ffmpeg_exe = ffmpeg or shutil.which('ffmpeg')
    proc = None
    if ffmpeg_exe:
        cmd = [
            ffmpeg_exe, '-y', '-loglevel', 'error',
            '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-s', f'{w}x{h}', '-r', str(fps), '-i', '-',
            '-vf', f'scale={w*2}:{h*2}:flags=neighbor',
            '-c:v', 'libx264', '-preset', 'fast', '-crf', '17',
            '-pix_fmt', 'yuv420p', '-movflags', '+faststart', str(out_mp4),
        ]
        proc = subprocess.Popen(cmd, stdin=subprocess.PIPE, stderr=subprocess.PIPE)

    count = 0
    written = 0
    prev_us = None
    first_us = None
    timeline_ms = 0.0
    next_emit_ms = 0.0
    step_ms = 1000.0 / fps
    last_rgb = None
    csv_rows = []
    err = ''
    try:
        for seq, start_us, skipped, raw in it:
            dt_ms = 0.0 if prev_us is None else ((start_us - prev_us) & 0xFFFFFFFF) / 1000.0
            if first_us is None:
                first_us = start_us
            prev_us = start_us
            csv_rows.append((seq, start_us, f'{dt_ms:.3f}', skipped))
            im = Image.frombytes('RGB', (w, h), raw, 'raw', 'RGB;16')
            if png_dir:
                im.save(png_dir / f'{seq:05d}.png')
            if proc is not None:
                rgb = im.tobytes()
                if is_debug:
                    proc.stdin.write(rgb)
                    written += 1
                else:
                    # Emit previous frame until timeline reaches this timestamp (real-time speed).
                    if last_rgb is not None:
                        target_ms = timeline_ms + min(max(dt_ms, 0.0), 2000.0)
                        while next_emit_ms < target_ms:
                            proc.stdin.write(last_rgb)
                            written += 1
                            next_emit_ms += step_ms
                        timeline_ms = target_ms
                    else:
                        proc.stdin.write(rgb)
                        written += 1
                        next_emit_ms = step_ms
                    last_rgb = rgb
            count += 1
        if proc is not None and not is_debug and last_rgb is not None and count == 1:
            proc.stdin.write(last_rgb)
            written += 1
    finally:
        if proc is not None:
            try:
                proc.stdin.close()
            except OSError:
                pass
            err = (proc.stderr.read() or b'').decode(errors='replace').strip()
            proc.stderr.close()
            rc = proc.wait()
            if rc != 0:
                raise RuntimeError(f'ffmpeg falló ({rc}): {err}')

    with csv_path.open('w', newline='', encoding='utf8') as f:
        cw = csv.writer(f)
        cw.writerow(['seq', 'start_us', 'dt_ms', 'skipped'])
        cw.writerows(csv_rows)

    if count and proc is not None and not keep_raw:
        crec_path.unlink(missing_ok=True)

    return {
        'frames': count,
        'written': written,
        'every': every,
        'csv': csv_path,
        'mp4': out_mp4 if proc is not None and count else None,
        'png_dir': png_dir,
        'ffmpeg': bool(ffmpeg_exe),
    }


if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    flags = {a for a in sys.argv[1:] if a.startswith('--')}
    if not 1 <= len(args) <= 2:
        sys.exit('Uso: psp_rec.py archivo.crec [salida.mp4] [--png] [--keep-raw]')
    out = Path(args[1]) if len(args) == 2 else None
    res = convert(args[0], out, dump_png='--png' in flags, keep_raw='--keep-raw' in flags)
    print(res)
