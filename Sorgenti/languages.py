from pathlib import Path
import struct
from keystone import Ks,KS_ARCH_X86,KS_MODE_32
import pefile
rows={}
for line in Path(__file__).with_name('menus.txt').read_text(encoding='utf8').splitlines():
    if not line or line.startswith('#'):continue
    k,*values=line.split('|')
    assert k not in rows and len(values)==9 and all(0<len(v)<=(40 if k in ('close89','hint261','session261','follow262') else 22) and '"' not in v and '%' not in v for v in values)
    rows[k]=values
def header(folder):
    h=['#ifdef LAB','static unsigned testLang=3;', '#define menuLang testLang','#else','#define menuLang (*(const unsigned char*)(raceBase+0x1ff4) ? *(const unsigned char*)(raceBase+0x1ff4) : *(const unsigned char*)(raceBase+0x1ff0))','#endif']
    for k,v in rows.items():
        h.append('static const char *const msg_'+k+'[9]={'+','.join('"'+s+'"' for s in v)+'};')
    h.append('#define TXT(key) msg_##key[menuLang<9?menuLang:0]')
    (folder/'menus.h').write_text('\n'.join(h)+'\n',encoding='utf8')
