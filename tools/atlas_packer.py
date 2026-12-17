from PIL import Image


def _prune_free_rects(free_rects):
    pruned = []
    n = len(free_rects)
    for i in range(n):
        ax, ay, aw, ah = free_rects[i]
        contained = False
        for j in range(n):
            if i == j:
                continue
            bx, by, bw, bh = free_rects[j]
            if ax >= bx and ay >= by and ax + aw <= bx + bw and ay + ah <= by + bh:
                contained = True
                break
        if not contained:
            pruned.append((ax, ay, aw, ah))
    return pruned


def _place_in_page(page_rects, rw, rh):
    best_idx = -1
    best_short = 1 << 30
    best_long = 1 << 30
    for idx, (fx, fy, fw, fh) in enumerate(page_rects):
        if rw <= fw and rh <= fh:
            short_side = min(fw - rw, fh - rh)
            long_side = max(fw - rw, fh - rh)
            if short_side < best_short or (short_side == best_short and long_side < best_long):
                best_short = short_side
                best_long = long_side
                best_idx = idx
    if best_idx < 0:
        return None

    px, py, _, _ = page_rects[best_idx]
    new_free = []
    for fx, fy, fw, fh in page_rects:
        if px >= fx + fw or px + rw <= fx or py >= fy + fh or py + rh <= fy:
            new_free.append((fx, fy, fw, fh))
            continue
        if px > fx:
            new_free.append((fx, fy, px - fx, fh))
        if px + rw < fx + fw:
            new_free.append((px + rw, fy, (fx + fw) - (px + rw), fh))
        if py > fy:
            new_free.append((fx, fy, fw, py - fy))
        if py + rh < fy + fh:
            new_free.append((fx, py + rh, fw, (fy + fh) - (py + rh)))

    page_rects[:] = _prune_free_rects(new_free)
    return px, py


def _try_pack_single_bin(items, bin_w, bin_h, padding):
    rects = [(padding, padding, bin_w - padding, bin_h - padding)]
    coords = []
    for it in items:
        pos = _place_in_page(rects, it["w"] + padding, it["h"] + padding)
        if pos is None:
            return None
        coords.append((it, pos[0], pos[1]))
    return coords


def pack_items_multipage(items, atlas_size=512, padding=2):
    """Deduplica por 'name', empaqueta con MaxRects-BSSF y re-empaqueta la cola al menor pow2."""
    unique_by_name = {}
    for it in items:
        if it["name"] not in unique_by_name:
            unique_by_name[it["name"]] = it

    unique_items = sorted(
        unique_by_name.values(),
        key=lambda it: (max(it["w"], it["h"]), it["w"] * it["h"]),
        reverse=True,
    )

    pages = []
    free_per_page = []

    def add_page():
        pages.append(Image.new("RGBA", (atlas_size, atlas_size), (0, 0, 0, 0)))
        free_per_page.append([(padding, padding, atlas_size - padding, atlas_size - padding)])

    add_page()
    for it in unique_items:
        rw = it["w"] + padding
        rh = it["h"] + padding
        placed = None
        for p_idx, free_rects in enumerate(free_per_page):
            pos = _place_in_page(free_rects, rw, rh)
            if pos is not None:
                placed = (p_idx, pos[0], pos[1])
                break
        if placed is None:
            add_page()
            p_idx = len(pages) - 1
            pos = _place_in_page(free_per_page[p_idx], rw, rh)
            if pos is None:
                raise RuntimeError(f"Sprite {it['name']} ({it['w']}x{it['h']}) exceeds atlas size {atlas_size}")
            placed = (p_idx, pos[0], pos[1])

        p_idx, ax, ay = placed
        pages[p_idx].paste(it["img"], (ax, ay))
        it["page"] = p_idx
        it["ax"] = ax
        it["ay"] = ay

    # Intentar re-empaquetar los sprites de la última página en potencias de 2 menores
    last_idx = len(pages) - 1
    tail_items = [it for it in unique_items if it["page"] == last_idx]
    if tail_items:
        candidates = []
        for w in (64, 128, 256, 512):
            for h in (64, 128, 256, 512):
                if w <= atlas_size and h <= atlas_size and (w * h) < (atlas_size * atlas_size):
                    candidates.append((w * h, w, h))
        candidates.sort()
        for _, cw, ch in candidates:
            coords = _try_pack_single_bin(tail_items, cw, ch, padding)
            if coords is not None:
                tail_img = Image.new("RGBA", (cw, ch), (0, 0, 0, 0))
                for it, ax, ay in coords:
                    tail_img.paste(it["img"], (ax, ay))
                    it["ax"] = ax
                    it["ay"] = ay
                pages[last_idx] = tail_img
                break

    for it in items:
        ref = unique_by_name[it["name"]]
        it["page"] = ref["page"]
        it["ax"] = ref["ax"]
        it["ay"] = ref["ay"]

    return pages
