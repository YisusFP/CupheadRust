"""Pack Unity HUD texels without interpolation, quantization or color conversion."""
from pathlib import Path
import re,sys
from PIL import Image

def build(assets, out):
    sheet=assets/'Texture2D/sactx-256x256-BC7-HUD-bdd85eb4.png'
    guid=re.search('guid: (.+)',Path(str(sheet)+'.meta').read_text())[1]
    source=Image.open(sheet).convert('RGBA')
    atlas=Image.new('RGBA',(256,128))
    checks=[]
    names=['hud_hp_dead']+[f'hud_hp_{i}' for i in range(1,10)]+['hud_hp_1_flash_0001']
    names += [f'hud_ch_card_flip_{i:04}' for i in range(1,7)]
    for i,name in enumerate(names):
        meta=(assets/'Sprite'/(name+'.asset')).read_text()
        if i==9:
            other=assets/'Texture2D/hud_hp_9.png'
            assert re.search('guid: (.+)',Path(str(other)+'.meta').read_text())[1] in meta
        assert (i==9 or guid in meta) and 'downscaleMultiplier: 1' in meta
        x,y,w,h=map(int,re.search(r'textureRect:\s+serializedVersion: 2\s+x: (\d+)\s+y: (\d+)\s+width: (\d+)\s+height: (\d+)',meta).groups())
        assert (w,h)==((78,32) if i<11 else (20,30))
        bitmap=Image.open(other).convert('RGBA') if i==9 else source
        sprite=bitmap.crop((x,bitmap.height-y-h,x+w,bitmap.height-y))
        if i<11: u,v=78*(i%3),32*(i//3)
        elif i<15: u,v=235,32*(i-11)
        else: u,v=157+22*(i-15),97
        atlas.paste(sprite,(u,v))
        checks.append(((u,v,u+w,v+h),sprite.tobytes()))
    out.parent.mkdir(exist_ok=True,parents=True)
    out.write_bytes(atlas.tobytes())
    saved=Image.frombytes('RGBA',atlas.size,out.read_bytes())
    for box,raw in checks: assert saved.crop(box).tobytes()==raw
    print(len(checks),'verified sprites,',out.stat().st_size,'bytes')
if __name__=='__main__':build(Path(sys.argv[1]),Path(sys.argv[2]))
