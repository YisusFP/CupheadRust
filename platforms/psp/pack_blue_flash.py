"""Compile the four frames of the supplied blue shot clip into one small GU page."""
from pathlib import Path
import json
import sys
from PIL import Image

HERE=Path(__file__).resolve().parent
TOOLS=HERE.parents[1]/"tools"
sys.path.insert(0,str(TOOLS))
from unity_extract import TEX_DIR, load_sprite
import pack

def build():
    mapping=json.loads((TOOLS/"cache/texture_guid.json").read_text())
    guids={k:str(Path(TEX_DIR)/Path(v).name) for k,v in mapping.items()}
    sheets={}
    atlas=Image.new("RGBA",(128,64))
    for i in range(4):
        frame,left,_,_,top=load_sprite(f"weapon_peashot_spark_{i+1:04}",guids,sheets)
        tile=Image.new("RGBA",(120,120))
        x,y=60+round(left),60-round(top)
        assert x>=0 and y>=0 and x+frame.width<=120 and y+frame.height<=120
        tile.paste(frame,(x,y))
        atlas.paste(tile.resize((32,64),Image.Resampling.LANCZOS),(32*i,0))
    target=pack.SOURCE/"psp_blue_flash.png"
    atlas.save(target)
    pack.convert(target)

if __name__=="__main__":
    build()
