"""Werner Werman's sheets for the PSP: assets/mouse_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_mouse.py [assets folder of the console]

One texel per pixel, sprites cut into several rectangles and grouped by moment of the fight, as in pack_bee.py. The
tables of frames are in mouse.tab, that only this level loads, as in pack_wally.py.

Writes mouse_atlas_N.gu, mouse_bg_atlas_N.gu, mouse.tab and mouse_sheets.h. Clips are the ones in shared/mouse_atlas.h and
shared/mouse_bg_atlas.h; `parts` says where the pieces of each frame are.
"""
from pathlib import Path
import re
import sys
import pack_baroness
from pack_bee import HERE, ROOT, SPLIT, UNIT, BeeAtlas, arrange
from pack_wally import Tables, clip_table

# Each line is drawn at the same time. `+`: clips that advance together, taken frame by frame.
GROUPS = """
MugMain MugBroken MugCat
SpringFlip SpringLand SpringBoil SpringLaunch SpringDeath Puff
Peek
CanUp+CanBack+CanShade CanIdle Drop+DropBack+DropShade
Intro
Move+MoveBack+MoveShade Wheels
CannonStart CannonIdle CannonShoot CannonEnd Cherry CherryBurst FireIntro FireLeft FireRight
Cloud
Catapult+Pump CatapultPump+PumpPump CatapultLoop CatapultShoot+PumpShoot BallBolt BallNut BallGum BallCap BallCoin
Dash+DashBack+DashShade+DashFist
DashLoop DashEnd+DashEndBack+DashEndShade
Swell+SwellBack+SwellShade+SwellRat
Boom
Cart+CartShade CartIdle+CartIdleShade TinFront+TinBack+Cannon ScissorUp ScissorDown
RatDown RatUpStart RatUpLoop RatUpEnd RatUp RatDownStart RatDownLoop RatDownEnd RatDying
FlameCharge FlameStart FlameLoop FlameEnd
SawA SawB SawC SawD SawE SawF SawHotA SawHotB SawHotC SawHotD SawHotE SawHotF
StickA StickB StickC StickD StickE StickF StickG StickH
CatRise
CatEnter
CatBreakL+CatBreakR+WallBurstL+WallBurstR+WallPiecesL+WallPiecesR
Body+ArmL+ArmR HeadIdle HeadBack Blink BlinkBack TailIdle TailSwitch
ClawStart Claw ClawEnd
PawRaise PawSlap PawHit PawLeaveStart PawLeave
WoodA WoodB WoodC WoodDeathA WoodDeathB WoodDeathC
JailStart JailLoop JailEnd
GhostIntro
GhostIdleA GhostIdleB
BlueStart BlueLoop BlueFire
PinkStart PinkLoop PinkFire
BlueBallIntro BlueBall BlueBallDeath PinkBallIntro PinkBall PinkBallDeath
GhostDeath
DeadHead+DeadBody+DeadFront+DeadDust DeadLoop
"""
BG_GROUPS = """
Room
Wall1
FrontA FrontB1 FrontB2 FloorFront
BulletA BulletB BulletC BulletD Die BlueSpool Table ThimbleA ThimbleB RedSpool
Wall2
Shelf
Wall3A
Wall3B Broken3A Broken3B1 Broken3B2
"""
EVERY_OTHER = set()


def up_to_date(out):
    header = HERE / "mouse_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))
    stems = "mouse_atlas", "mouse_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "mouse.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.qoi")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in stems]
    sources += [HERE / f"pack_{name}.py" for name in ("mouse", "bee", "wally", "clown", "baroness", "grim")]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("mouse: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    tab, bodies = Tables("mouse"), []
    for stem, space, groups in (("mouse_atlas", "mouse_art", GROUPS), ("mouse_bg_atlas", "mouse_bg", BG_GROUPS)):
        atlas = BeeAtlas(stem)
        pages, _, clips, frames, parts, first = arrange(atlas, [(groups, UNIT)], out, {}, EVERY_OTHER, bleed=True)
        tab.add(space, "SpriteFrame", "frames", frames)
        tab.add(space, "SpritePart", "parts", parts)
        tab.add(space, "uint16_t", "first", first)
        body = f"namespace {space} {{\nconstexpr int pages = {pages};\nenum Clip {{ {', '.join(atlas.names)} }};\n"
        bodies.append(body + clip_table("clips", clips, atlas.names) + tab.declare(space) + "}\n")
    (out / "mouse.tab").write_bytes(tab.data)
    print(f"mouse.tab: {len(tab.data)} bytes")
    text = "#pragma once\n// platforms/psp/pack_mouse.py. Include atlas_types.h first.\n" + "".join(bodies) + tab.text()
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    target = HERE / "mouse_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("mouse_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
