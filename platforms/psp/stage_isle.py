"""Compile the existing scene sources for GU without modifying the PC project."""
from pathlib import Path
import re
import sys

src = Path("../../shared")
out = Path(".isle")
out.mkdir(exist_ok=True)
seen = set()
from pack_native_fonts import header
layout_file=out/"native_fonts.h"
if not layout_file.exists() or layout_file.read_text()!=header():
    layout_file.write_text(header())


def stage(name):
    if name == "ffi_core.h" or name in seen or not (src / name).is_file():
        return
    seen.add(name)
    code = (src / name).read_text(encoding="utf8")
    if name == "menu_profile.cpp":
        # Half-point increments are exactly representable at these totals.
        code = re.sub(r"const double pct = [^;]+;", lambda m: re.sub(r"([0-9]+[.][05])\b", r"\1f",m[0].replace("double","float")),code)
    if name == "render_end.cpp":
        code = code.replace("const double angle = 30.0 - 26.0 * ease","const float angle = 30.f - 26.f * ease")
        code = code.replace("const double rad = angle * (3.14159265358979323846 / 180.0)","const float rad = angle * (3.14159265f / 180.f)")
    # Avoid pulling the exception and pthread runtime into module startup.
    if name == "worldmap_depth.h":
        code = code.replace("#include <vector>", '#include "../isle_map_pieces.h"')
        code = code.replace("std::vector<SDL_Rect>", "MapPieces")
        code = code.replace("pieces.swap(remainder);", "pieces = remainder;")
    if name == "worldmap.cpp":
        code = code[:code.index("    struct TileRegion")] + """
    static_assert(sizeof(MAP_BRIDGE_DEPTH)/sizeof(*MAP_BRIDGE_DEPTH)<=5);
    static MapPieces regions[MAP_TILE_COUNT];
    static bool ready=false;
    if(!ready){
        for(int tile=0;tile<MAP_TILE_COUNT;++tile){
            auto& pieces=regions[tile];
            pieces.push_back(map_tile_rect(tile));
            subtract_map_rect(pieces, MAP_NORTH_PLATEAU_PATCH);
            for(const auto& bridge : MAP_BRIDGE_DEPTH)
                subtract_map_rect(pieces, bridge.map_rect);
        }
        ready=true;
    }
    for(int tile=0;tile<MAP_TILE_COUNT;++tile)
        for(const auto& piece : regions[tile])
            draw_top_tile_region(r, ms, top_tiles, tile, piece);
}

""" + code[code.index("static void draw_bridge_region"):]
    if name in ("house_tutorial.cpp","worldmap.cpp","bitmap_font.cpp"):
        code = code.replace("#include <string>", '#include "../isle_wrap.h"')
        if name=="bitmap_font.cpp":
            code = '#include "native_fonts.h"\nextern bool psp_full_fonts;\nunsigned game_io_retry_epoch();\n'+code
            code = code.replace("SDL_Texture *tex = bank.tex[id].tex;", """
    SDL_Texture *tex = bank.tex[id].tex;
    static Sprite native[BMF_COUNT]{};
    static unsigned triedEpoch[BMF_COUNT]{};
    if(psp_full_fonts && !native[id].tex && triedEpoch[id]!=game_io_retry_epoch()){
        triedEpoch[id]=game_io_retry_epoch();
        native[id]=load_sprite(r,native_path[id],SDL_BLENDMODE_BLEND);
    }
    const bool full=psp_full_fonts && native[id].tex;
    if(full)tex=native[id].tex;""")
            code = code.replace("SDL_FRect dst = {", """
                if(full){
                    const auto* pos=native_xy[id][g-def.glyphs];
                    src.x=pos[0];
                    src.y=pos[1];
                }
                SDL_FRect dst = {""")
            code = code[:code.index("    std::string out;")] + """
    IsleText out(id, scale, max_width, text);
    """ + code[code.index("bmf_draw_text(r, bank, id, out.c_str()"):]
            code = code.replace("out.c_str()", "out.text")
        else:
            if name=="worldmap.cpp":
                code = code[:code.index("    std::string raw;")] + r"""
    char raw[2048];
    bool prefix = npc_id==MAP_NPC_NONE && speaker && *speaker;
    std::snprintf(raw,sizeof raw,"%s%s%s",prefix?speaker:"",prefix?"\n":"",body?body:"");
""" + code[code.index("    const BitmapFontId fid",code.index("    std::string raw;")):]
            else:
                code = code[:code.index("    std::string raw(")] + "    const char* raw=raw_txt;\n" + code[code.index("    SDL_SetRenderDrawBlendMode",code.index("    std::string raw(")):]
            code = code[:code.index("    std::vector<std::string> lines;")] + """
    IsleText joined(fid, scale, max_text_w, raw, true);
    float max_lw=joined.widest, last_lw=joined.last;
""" + code[code.index("    const float pad_x",code.index("    std::string joined;")):]
            code=code.replace("lines.size()", "joined.lines").replace("joined.c_str()", "joined.text")
    if name == "audio.h":
        code = '#include "../isle_audio.h"\n'
    if name == "render_end.cpp":
        code = code[:code.index("            if (SDL_RenderTargetSupported")] + code[code.index("            audio_play_sfx(audio, bank.sfx_vinyl_scratch"):]
    if name == "render_tree.cpp":
        # Cull stationary scenery in camera space, keeping original sprite indices.
        code = code.replace('#include "tree_atlas.h"', '#include "tree_atlas.h"\n#include "../tree_visibility.h"')
        for start, end, first, last in (("0", "TREE_DECOR_FRONT", "0", "visible.front"),
                                        ("TREE_DECOR_FRONT", "TREE_DECOR_COUNT", "visible.front", "visible.count")):
            loop = f"for (int i = {start}; i < {end}; ++i)\n    {{"
            if code.count(loop) != 1:
                raise ValueError("unexpected tree render loop")
            setup = """static TreeVisibleDecor visible;
    visible.update(g_cam_x,g_cam_y,g_cam_zoom);
    // Record the scenery first and skip what later pieces cover (occlusion.h).
    bool layered = gu_layers_begin();
    if (layered) {
        for (int j=0; j<visible.count; ++j) {
            gu_layers_mark(visible.index[j]);
            draw_decor(r, assets, v, TREE_DECOR[visible.index[j]]);
        }
        layered = gu_layers_solve();
    }
    """ if first=="0" else ""
            code = code.replace(loop, setup + f"for (int j={first}; j<{last}; ++j)\n    {{\n        const int i=visible.index[j];")
        draw = "        draw_decor(r, assets, v, TREE_DECOR[i]);\n"
        if code.count(draw) != 2:
            raise ValueError("unexpected tree decor draw")
        code = code.replace(draw, "        if (layered) gu_layers_draw(i);\n        else draw_decor(r, assets, v, TREE_DECOR[i]);\n")
        code = code.replace('#include "../tree_visibility.h"', """#include "../tree_visibility.h"
bool gu_layers_begin();
void gu_layers_mark(int);
bool gu_layers_solve();
void gu_layers_draw(int);""")
        # Only the nine unmasked forest tiles alongside the vertical trunk.
        # Leave destination and pivot in original world units.
        src_rect = "    const SDL_Rect src = {s.x, s.y, s.w, s.h};"
        if code.count(src_rect) != 1:
            raise ValueError("tree blit source changed")
        code = code.replace(src_rect, """    SDL_Rect src = {s.x, s.y, s.w, s.h};
#ifdef CUPHEAD_LIVE
    if (d.mat == 0 && d.spr == 50 && s.page == 14) {
        if (auto* sheet = ::live_tree_sheet()) {
            tex = sheet;
            src = {2, 2, 171, 171};
        }
    }
#endif""")
        code = code.replace('#include "../tree_visibility.h"', '#include "../tree_visibility.h"\n#ifdef CUPHEAD_LIVE\nSDL_Texture* live_tree_sheet();\n#endif')
        # Replace the PC render targets with the PSP cutout strips in scene order.
        code = code[:code.index("SDL_Renderer *g_mask_r")] + code[code.index("void draw_ray("):]
        code = code[:code.index("    if (!ensure_mask_targets")] + """
    if (d.mat == 2)
        tree_window_draw(tex, int(&d - TREE_DECOR), wx, wy);
""" + code[code.index("\n}\n\n} // namespace", code.index("    if (!ensure_mask_targets")):]
        code = code[:code.index("    if (ensure_mask_targets")] + code[code.index("    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);", code.index("    if (ensure_mask_targets")):]
    if name == "title_menu.cpp":
        # Keep the options card and replace only its static keyboard sheet.
        start=code.index("        draw_ui_spr(r, a.ui_official, L ? UI_CONTROLS_SHEET_ES")
        code=code[:start]+"        draw_controls_psp(r,a.fonts,L!=0);\n        return;\n"+code[code.index("    }",start):]
        pos=code.index("namespace")
        code=code[:pos]+"void draw_controls_psp(SDL_Renderer*,const BitmapFontBank&,bool);\n"+code[pos:]
        # Skip the PC-only full-screen postprocessing and 1280x720 readback.
        code = code[:code.index("static void ensure_vignette_loaded")] + code[code.index("static void draw_slot_spr"):]
        code = code.replace("    ensure_vignette_loaded(r, a);", "")
        code = code.replace("menu_slider_gain(ms.master_vol) * menu_slider_gain(ms.music_vol)", "1.0f")
        code = code[:code.index("bool title_menu_needs_postfx")] + code[code.index("void title_menu_render_bg"):]
        code = code[:code.index("static void draw_bottom_prompts")] + """
static void draw_bottom_prompts(SDL_Renderer*r,const BitmapFontBank& fonts,uint8_t lang,bool back,bool erase){
    const char* msg = erase ? (lang?"X  ACEPTAR     O  VOLVER     TRIANGULO  BORRAR":"X  CONFIRM     O  BACK     TRIANGLE  DELETE")
        : back ? (lang?"X  ACEPTAR     O  VOLVER":"X  CONFIRM     O  BACK") : (lang?"X  ACEPTAR":"X  CONFIRM");
    bmf_draw_text(r,fonts,BMF_VOGUE_EXTRABOLD,msg,640,686,31,SDL_Color{255,241,205,255},true);
}
""" + code[code.index("static void draw_title_stage_bg"):]
        code = code.replace("draw_bottom_prompts(r, a.ui_official,", "draw_bottom_prompts(r, a.fonts,")
        # El circulo negro, a la resolucion de la consola (menu_detail.h).
        if code.count("    draw_iris(r, a.iris_pages, ") != 2:
            raise ValueError("title iris changed")
        code = code.replace("    draw_iris(r, a.iris_pages, ", "    draw_iris_psp(r, a.iris_pages, ")
        code = code.replace("void draw_controls_psp(", "void draw_iris_psp(SDL_Renderer*,const Sprite*,float,bool);\nvoid draw_controls_psp(", 1)
    if name == "menu_profile.cpp":
        code = code.replace('"build/saves.dat"', '"isla1.dat"')
        code = code.replace('mkdir("build", 0755);', '').replace('getpid()', '1')
        code = code.replace('std::snprintf(temp, sizeof(temp), "%s.%lu.tmp", profile_path, process_id);',
                            'std::snprintf(temp, sizeof(temp), "isla1.tmp"); (void)process_id;')
        code = code.replace(
            '    const bool closed = std::fclose(file) == 0;\n    if (written && closed)',
            '    const bool closed = std::fclose(file) == 0;\n'
            '    bool verified = false;\n'
            '    if (written && closed) {\n'
            '        if (FILE *chk = std::fopen(temp, "rb")) {\n'
            '            uint8_t check[sizeof(bytes) + 1];\n'
            '            const size_t got = std::fread(check, 1, sizeof(check), chk);\n'
            '            const bool ok_read = !std::ferror(chk);\n'
            '            const bool ok_close = std::fclose(chk) == 0;\n'
            '            verified = ok_read && ok_close && got == sizeof(bytes) && std::memcmp(check, bytes, sizeof(bytes)) == 0;\n'
            '        }\n'
            '    }\n'
            '    if (verified)'
        )
        code = code.replace('#include <cerrno>', '#include <cerrno>\n#include <cstring>')
        code = code.replace("std::rename(temp, profile_path)", "isle_commit(temp, profile_path)")
    if name == "equip_menu_render.cpp":
        # Position the card directly on the GU framebuffer.
        code = code[:code.index("    if (!assets.card_target)")] + code[code.index("    // Fondo: el mapa"):]
        code = code[:code.index("    if (!assets.card_target)")] + """
    r->ox = 640.f + EQUIP_PLAYERS_X - HALF_W;
    r->oy = 360.f - EQUIP_PLAYERS_Y - st.pos_y - HALF_H;
""" + code[code.index("    if (st.rot > 90.0f)", code.index("void equip_menu_render(")):]
        code = code[:code.index("    SDL_SetRenderTarget(r, prev);")] + "    r->ox=r->oy=0;\n}\n"
    if name.endswith(".cpp"):
        if name in ("worldmap_entry.cpp","worldmap_card.cpp","house_tutorial.cpp"):
            code=code.replace('"Z"', '"X"')
        if name == "shop_scene.cpp":
            code=code.replace("ESC / X / Z: EXIT","O / TRIANGLE  EXIT").replace("LEFT/RIGHT: BROWSE   Z: BUY   ESC / X: EXIT","LEFT/RIGHT  BROWSE    X  BUY    O / TRIANGLE  EXIT")
        # Avisos de teclado de PC con el boton de PSP. recetas/textos traduce estas mismas frases.
        for old,new in {"worldmap.cpp":[("Z : CONFIRM","X  CONFIRM"),("Press TAB in plane levels","Press L in plane levels")],
                "render_end.cpp":[('            const SDL_Color sh = {18, 14, 12, 200};\n'
                                   '            const SDL_Color eq = {235, 224, 198, 230};\n'
                                   '            bmf_draw_text_right(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, tr("SHIFT : EQUIP"), 1247.0f, 687.0f, 22.0f, sh);\n'
                                   '            bmf_draw_text_right(r, g_win_fonts, BMF_MEMPHIS_MEDIUM, tr("SHIFT : EQUIP"), 1246.0f, 686.0f, 22.0f, eq);\n',""),
                                  ("PRESS Z TO CONTINUE","PRESS X TO CONTINUE")],
                "render_shmup_tutorial.cpp":[("Z: EXIT","X: EXIT"),(" (TAB)"," (L)")],
                "render_dice_gate.cpp":[('"Z: ','"X: '),('"Z (','"X (')]}.get(name,[]):
            assert old in code,(name,old)
            code=code.replace(old,new)
        for obj in ("g_shop_audio","g_dice_audio","g_maus_audio"):
            clips=re.findall(obj+r"\.(\w+) = load_wav",code)
            if clips:
                code+="\nvoid release_"+obj+"(){\n"
                code+="".join("    free_wav(&"+obj+"."+c+");\n" for c in clips)
                code+="    "+obj+"={};\n}\n"
        if name=="render_end.cpp":
            code+="\nvoid release_win_vox(){free_wav(&g_vo_new_record);free_wav(&g_vo_perfect);g_win_vox_loaded=false;}\n"
        code = code.replace("audio.dev","audio.sema")
        code = code.replace("SDL_LockAudioDevice(audio.sema)", "audio_lock(&audio)")
        code = code.replace("SDL_UnlockAudioDevice(audio.sema)", "audio_unlock(&audio)")
        code = code.replace("audio_play_sfx_unlocked(", "isle_play(")
        code = code.replace("shop_tick(", "isle_shop_tick(")
        code = code.replace("SDL_RenderPresent(r);","gu_present(nullptr,nullptr);")
        code = '#include "../isle_audio.h"\n' + code
    for dep in re.findall(r'^#include "([\w.]+)"',code,re.M):
        stage(dep)
    file = out / name
    if not file.exists() or file.read_bytes()!=code.encode():
        file.write_bytes(code.encode())


for module in sys.argv[1:]:
    stage(module + ".cpp")
(out / "stamp").touch()
