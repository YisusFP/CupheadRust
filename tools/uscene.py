"""Cargador minimo de escenas .unity (YAML de Unity) para los dump_*.py.

Uso: from uscene import Scene; s = Scene(path, guidmap_json)
- s.objs[fileID] = (clase, dict)
- s.go_name(go_id), s.world(transform_id) -> (x, y, sx, sy, rotz_grados)
- s.monos(script_name) -> lista de (fileID, dict, go_id)
"""
import json
import math
import re
import yaml


class _L(yaml.SafeLoader):
    pass


def _unk(loader, suffix, node):
    if isinstance(node, yaml.MappingNode):
        return loader.construct_mapping(node, deep=True)
    if isinstance(node, yaml.SequenceNode):
        return loader.construct_sequence(node, deep=True)
    return loader.construct_scalar(node)


_L.add_multi_constructor('tag:unity3d.com', _unk)
_L.add_multi_constructor('!', _unk)

_HDR = re.compile(r'^--- !u!(\d+) &(-?\d+)( stripped)?', re.M)


class Scene:
    def __init__(self, path, guidmap=None):
        txt = open(path, encoding='utf-8').read()
        self.guid = json.load(open(guidmap)) if guidmap else {}
        self.objs = {}
        heads = list(_HDR.finditer(txt))
        for i, h in enumerate(heads):
            end = heads[i + 1].start() if i + 1 < len(heads) else len(txt)
            body = txt[h.end():end]
            try:
                d = yaml.load(body, Loader=_L) or {}
            except yaml.YAMLError:
                continue
            (cls, val), = d.items() if len(d) == 1 else (list(d.items())[0],)
            self.objs[int(h.group(2))] = (cls, val or {})
        # transform de cada GameObject
        self.go_tr = {}
        for fid, (cls, v) in self.objs.items():
            if cls in ('Transform', 'RectTransform'):
                go = v.get('m_GameObject', {}).get('fileID')
                self.go_tr[go] = fid
        self._wcache = {}

    def go_name(self, go):
        o = self.objs.get(go)
        return o[1].get('m_Name', '?') if o else '?'

    def path(self, go):
        names = []
        tr = self.go_tr.get(go)
        while tr:
            v = self.objs[tr][1]
            names.append(self.go_name(v['m_GameObject']['fileID']))
            tr = v.get('m_Father', {}).get('fileID')
        return '/'.join(reversed(names))

    def world(self, tr):
        """(x, y, sx, sy, rot_z) en mundo, componiendo padres (solo rotacion en z)."""
        if tr in self._wcache:
            return self._wcache[tr]
        v = self.objs[tr][1]
        p = v.get('m_LocalPosition', {})
        s = v.get('m_LocalScale', {})
        q = v.get('m_LocalRotation', {})
        lx, ly = float(p.get('x', 0)), float(p.get('y', 0))
        lsx, lsy = float(s.get('x', 1)), float(s.get('y', 1))
        qz, qw = float(q.get('z', 0)), float(q.get('w', 1))
        lr = math.degrees(2 * math.atan2(qz, qw))
        fa = v.get('m_Father', {}).get('fileID')
        if fa:
            px, py, psx, psy, pr = self.world(fa)
            c, sn = math.cos(math.radians(pr)), math.sin(math.radians(pr))
            x = px + (c * lx * psx - sn * ly * psy)
            y = py + (sn * lx * psx + c * ly * psy)
            r = (px, py, psx * lsx, psy * lsy, pr + lr)
            r = (x, y, psx * lsx, psy * lsy, pr + lr)
        else:
            r = (lx, ly, lsx, lsy, lr)
        self._wcache[tr] = r
        return r

    def go_world(self, go):
        return self.world(self.go_tr[go])

    def active(self, go):
        tr = self.go_tr.get(go)
        while tr:
            v = self.objs[tr][1]
            g = self.objs[v['m_GameObject']['fileID']][1]
            if int(g.get('m_IsActive', 1)) == 0:
                return False
            tr = v.get('m_Father', {}).get('fileID')
        return True

    def comps(self, go):
        g = self.objs[go][1]
        out = []
        for c in g.get('m_Component', []):
            fid = list(c.values())[0]['fileID']
            if fid in self.objs:
                out.append((fid,) + self.objs[fid])
        return out

    def script_name(self, mono):
        g = mono.get('m_Script', {}).get('guid')
        return self.guid.get(g, g)

    def monos(self, name):
        out = []
        for fid, (cls, v) in self.objs.items():
            if cls == 'MonoBehaviour' and self.script_name(v) == name:
                out.append((fid, v, v['m_GameObject']['fileID']))
        return out
