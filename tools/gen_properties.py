"""Genera las propiedades de un jefe (LevelProperties.<Nombre>.GetMode) como constantes Rust: estructuras por grupo de
propiedades, enums States/Pattern, la tabla de estados de un modo (hp, tiempos, patrones y valores por estado), la linea
de tiempo (vida y eventos de cambio de estado) y GetPatternByID.
Uso: UNITY_SCRIPTS=<.../Scripts/Assembly-CSharp> python3 gen_properties.py <Nombre> <Easy|Normal|Hard> <salida.rs>"""
import os, re, sys

SRC = open(os.path.join(os.environ["UNITY_SCRIPTS"], "LevelProperties.cs"), encoding="utf-8", errors="ignore").read()


def match_block(s, i):
    """i apunta a '{': devuelve el indice del '}' que lo cierra (ignora cadenas)."""
    depth, in_str = 0, False
    while i < len(s):
        c = s[i]
        if in_str:
            if c == "\\":
                i += 1
            elif c == '"':
                in_str = False
        elif c == '"':
            in_str = True
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    raise ValueError("llave sin cerrar")


RUST_KEYWORDS = {
    "as", "async", "await", "become", "box", "break", "const", "continue", "crate", "do", "dyn", "else", "enum",
    "extern", "false", "final", "fn", "for", "if", "impl", "in", "let", "loop", "match", "mod", "move", "mut",
    "override", "priv", "pub", "ref", "return", "self", "static", "struct", "super", "trait", "true", "try",
    "type", "typeof", "unsafe", "unsized", "use", "virtual", "where", "while", "yield",
}


def snake(n):
    s = re.sub(r"(?<=[a-z0-9])([A-Z])", r"_\1", n).lower()
    return s + "_" if s in RUST_KEYWORDS else s


TYPES = {"float": "f32", "int": "i32", "bool": "bool", "string": "&'static str", "string[]": "&'static [&'static str]",
         "MinMax": "(f32, f32)"}


def rust_type(t, enums):
    if t in TYPES:
        return TYPES[t]
    if t in enums:
        return t
    raise ValueError("tipo no soportado: " + t)


# ---------- parser de expresiones C# (new X(...), arreglos, cadenas, numeros) ----------
class P:
    def __init__(self, s):
        self.s, self.i = s, 0

    def ws(self):
        while self.i < len(self.s) and self.s[self.i].isspace():
            self.i += 1

    def peek(self, t):
        self.ws()
        return self.s.startswith(t, self.i)

    def eat(self, t):
        self.ws()
        assert self.s.startswith(t, self.i), (t, self.s[self.i:self.i + 40])
        self.i += len(t)

    def value(self):
        self.ws()
        s = self.s
        if s[self.i] == '"':
            j = self.i + 1
            while s[j] != '"':
                j += 2 if s[j] == "\\" else 1
            v = s[self.i + 1:j]
            self.i = j + 1
            return ("str", v)
        if s.startswith("string.Empty", self.i):
            self.i += len("string.Empty")
            return ("str", "")
        if s.startswith("new ", self.i):
            self.i += 4
            m = re.compile(r"[\w.]+(\[\d*\])*(\[\])?").match(s, self.i)
            ty = m.group(0)
            self.i = m.end()
            self.ws()
            if "[" in ty:  # arreglo: new T[n] { ... } o new T[n]
                n = re.search(r"\[(\d+)\]", ty)
                items = []
                if self.peek("{"):
                    self.eat("{")
                    while not self.peek("}"):
                        items.append(self.value())
                        if self.peek(","):
                            self.eat(",")
                    self.eat("}")
                return ("arr", ty.split("[")[0], items, int(n.group(1)) if n else len(items))
            self.eat("(")
            args = []
            while not self.peek(")"):
                args.append(self.value())
                if self.peek(","):
                    self.eat(",")
            self.eat(")")
            return ("new", ty, args)
        m = re.compile(r"-?\d+(\.\d+)?([eE][-+]?\d+)?f?|[A-Za-z_][\w.]*").match(s, self.i)
        self.i = m.end()
        t = m.group(0)
        if t[0].isdigit() or t[0] == "-":
            return ("num", t.rstrip("f"), t.endswith("f"))
        return ("id", t)


def fmt(v, ty, enums, groups):
    k = v[0]
    if ty == "float":
        return "%sf32" % (v[1] if "." in v[1] or "e" in v[1] else v[1] + ".0")
    if ty == "int":
        return v[1]
    if ty == "bool":
        return v[1]
    if ty == "string":
        return '"%s"' % v[1]
    if ty == "MinMax":
        a, b = v[2]
        return "(%s, %s)" % (fmt(a, "float", enums, groups), fmt(b, "float", enums, groups))
    if ty == "string[]":
        return "&[%s]" % ", ".join('"%s"' % x[1] for x in v[2])
    if ty in enums:
        return "%s::%s" % (ty, v[1].split(".")[-1])
    if ty in groups:
        fields = groups[ty]
        return "%s { %s }" % (ty, ", ".join("%s: %s" % (snake(n), fmt(a, t, enums, groups)) for (t, n), a in zip(fields, v[2])))
    raise ValueError(ty)


def main():
    name, mode, out = sys.argv[1], sys.argv[2], sys.argv[3]
    a = SRC.index("public class %s : AbstractLevelProperties<" % name)
    cls = SRC[a:match_block(SRC, SRC.index("{", a)) + 1]
    enums = {}
    for m in re.finditer(r"public enum (\w+)\s*\{(.*?)\}", cls, re.S):
        enums[m.group(1)] = [x.split("=")[0].strip() for x in m.group(2).split(",") if x.strip()]
    groups = {}
    for m in re.finditer(r"public class (\w+) : AbstractLevelPropertyGroup\s*\{", cls):
        body = cls[m.end() - 1:match_block(cls, m.end() - 1) + 1]
        ctor = re.search(r"public %s\(([^)]*)\)" % m.group(1), body)
        fields = [tuple(p.strip().rsplit(" ", 1)) for p in ctor.group(1).split(",") if p.strip()]
        groups[m.group(1)] = fields
    # State: grupos que recibe despues de (healthTrigger, patterns, stateName)
    sm = re.search(r"public State\(float healthTrigger, Pattern\[\]\[\] patterns, States stateName,?([^)]*)\)", cls)
    state_fields = [tuple(p.strip().split(" ")) for p in sm.group(1).split(",") if p.strip()]  # (Tipo, nombre)
    state_fields = [(t, n) for t, n in state_fields]
    # GetMode
    gm = cls[cls.index("public static %s GetMode" % name):]
    gm = gm[:match_block(gm, gm.index("{")) + 1]
    cm = re.search(r"case Level\.Mode\.%s:(.*?)(?=case Level\.Mode\.|default:|\n\t\t\t}\n\t\t\treturn)" % mode, gm, re.S)
    if not cm:
        cm = re.search(r"default:(.*?)(?=\n\t\t\t}\n\t\t\treturn)", gm, re.S)
    body = cm.group(1)
    hp = re.search(r"hp = (\d+);", body).group(1)
    gt = re.search(r"new Level\.GoalTimes\(([^)]*)\)", body)
    states = []
    for m in re.finditer(r"list\.Add\(new State\(", body):
        p = P(body)
        p.i = m.end() - len("new State(")
        states.append(p.value())
    # timeline
    tm = cls[cls.index("public Level.Timeline CreateTimeline"):]
    tm = tm[:match_block(tm, tm.index("{")) + 1]
    tcase = re.search(r"case Level\.Mode\.%s:(.*?)break;" % mode, tm, re.S) or re.search(r"default:(.*?)break;", tm, re.S)
    health = re.search(r"timeline\.health = ([\d.]+)f;", tcase.group(1)).group(1)
    events = re.findall(r'new Level\.Timeline\.Event\("(\w+)", ([\d.]+)f\)', tcase.group(1))
    # GetPatternByID
    ids = re.findall(r'case "(\w+)":\s*return Pattern\.(\w+);', cls)

    L = ["// Generado por tools/gen_properties.py desde LevelProperties.%s (modo %s). NO editar a mano." % (name, mode),
         "#![allow(dead_code)]", ""]
    for en, vals in enums.items():
        L += ["#[derive(Clone, Copy, Debug, PartialEq, Eq)]", "pub enum %s {" % en] + ["    %s," % v for v in vals] + ["}", ""]
    for gn, fields in groups.items():
        L += ["#[derive(Clone, Copy, Debug)]", "pub struct %s {" % gn] + ["    pub %s: %s," % (snake(n), rust_type(t, enums)) for t, n in fields] + ["}", ""]
    L += ["#[derive(Clone, Copy, Debug)]", "pub struct State {", "    pub health_trigger: f32,",
          "    pub patterns: &'static [&'static [Pattern]],", "    pub name: States,"]
    L += ["    pub %s: %s," % (snake(n), t) for t, n in state_fields] + ["}", ""]
    L += ["pub const HP: i32 = %s;" % hp, "pub const GOAL_TIMES: (f32, f32, f32) = (%s);" % ", ".join(x.strip().rstrip("f") + "f32" for x in gt.group(1).split(",")),
          "pub const TIMELINE_HEALTH: f32 = %s;" % (health if "." in health else health + ".0"),
          "/// (nombre del estado, fraccion de vida en que se activa)",
          "pub const TIMELINE_EVENTS: [(&str, f32); %d] = [%s];" % (len(events), ", ".join('("%s", %sf32)' % e for e in events)), ""]
    pat_first = enums["Pattern"][0]
    L.append("pub static STATES: [State; %d] = [" % len(states))
    for st in states:
        args = st[2]
        ht, pats, sname = args[0], args[1], args[2]
        prow = []
        for row in pats[2]:
            items = row[2] if row[2] else ([("id", "Pattern." + pat_first)] * row[3] if row[3] and not row[2] and False else [])
            if not row[2] and row[3]:  # new Pattern[n] sin llaves: n valores por defecto (primer enum)
                items = [("id", "Pattern." + pat_first)] * row[3]
            prow.append("&[%s]" % ", ".join("Pattern::%s" % i[1].split(".")[-1] for i in items))
        L.append("    State {")
        L.append("        health_trigger: %s," % fmt(ht, "float", enums, groups))
        L.append("        patterns: &[%s]," % ", ".join(prow))
        L.append("        name: States::%s," % sname[1].split(".")[-1])
        for (t, n), v in zip(state_fields, args[3:]):
            L.append("        %s: %s," % (snake(n), fmt(v, t, enums, groups)))
        L.append("    },")
    L += ["];", "", "pub fn pattern_by_id(id: &str) -> Option<Pattern> {", "    match id.to_ascii_uppercase().as_str() {"]
    L += ['        "%s" => Some(Pattern::%s),' % i for i in ids] + ["        _ => None,", "    }", "}", ""]
    open(out, "w", encoding="utf-8", newline="\n").write("\n".join(L))
    print("ok", out, len(states), "estados")


main()
