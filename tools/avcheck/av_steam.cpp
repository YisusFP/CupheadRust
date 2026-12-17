// Lectura de `<traza>_av.jsonl` (AvCapture.cs): una linea por cuadro con `f`, `sfx` y, cada 6 cuadros,
// `sp` (SpriteRenderer: o, s, l, fx, b) y `bx` (Collider2D: o, t, tag, b). `b` = centro y semiejes.
#include "av.h"
#include <cstdlib>
#include <fstream>

namespace
{
struct P
{
    const char *s;
    void ws()
    {
        while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n')
            s++;
    }
    bool eat(char c)
    {
        ws();
        if (*s != c)
            return false;
        s++;
        return true;
    }
    std::string str()
    {
        ws();
        std::string out;
        if (*s != '"')
            return out;
        s++;
        while (*s && *s != '"')
        {
            if (*s == '\\' && s[1])
                s++;
            out += *s++;
        }
        if (*s == '"')
            s++;
        return out;
    }
    double num()
    {
        ws();
        char *e = nullptr;
        double v = std::strtod(s, &e);
        s = e;
        return v;
    }
    void skip() // valor que no interesa
    {
        ws();
        if (*s == '"')
            str();
        else if (*s == '[' || *s == '{')
        {
            const char open = *s, close = open == '[' ? ']' : '}';
            s++;
            int depth = 1;
            while (*s && depth)
            {
                if (*s == '"')
                {
                    str();
                    continue;
                }
                if (*s == open)
                    depth++;
                else if (*s == close)
                    depth--;
                s++;
            }
        }
        else
            num();
    }
};

void parse_objs(P &p, std::vector<AvObj> &out, bool colliders)
{
    if (!p.eat('['))
        return;
    if (p.eat(']'))
        return;
    do
    {
        if (!p.eat('{'))
            return;
        AvObj o;
        if (!p.eat('}'))
        {
            do
            {
                const std::string k = p.str();
                p.eat(':');
                if (k == "o")
                    o.key = p.str();
                else if (k == "s")
                    o.sprite = p.str();
                else if (k == "t")
                {
                    const std::string t = p.str();
                    o.shape = t.empty() ? 'P' : t[0];
                }
                else if (k == "b")
                {
                    p.eat('[');
                    o.cx = (float)p.num();
                    p.eat(',');
                    o.cy = (float)p.num();
                    p.eat(',');
                    o.hx = (float)p.num();
                    p.eat(',');
                    o.hy = (float)p.num();
                    p.eat(']');
                }
                else
                    p.skip();
            } while (p.eat(','));
            p.eat('}');
        }
        // Los cuatro BoxCollider2D hijos de la luna se comparan como un grupo (el port no los nombra).
        if (colliders && o.key.rfind("MoonLady/Collider", 0) == 0)
            o.key = "MoonLady/Collider*";
        out.push_back(o);
    } while (p.eat(','));
    p.eat(']');
}
}

bool av_load_steam(const std::string &path, AvTrace &out)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
        return false;
    std::string line;
    while (std::getline(in, line))
    {
        P p{line.c_str()};
        if (!p.eat('{'))
            continue;
        AvFrame fr;
        bool has_f = false;
        if (!p.eat('}'))
        {
            do
            {
                const std::string k = p.str();
                p.eat(':');
                if (k == "f")
                {
                    fr.f = (int)p.num();
                    has_f = true;
                }
                else if (k == "sfx")
                {
                    p.eat('[');
                    if (!p.eat(']'))
                    {
                        do
                            fr.sfx.push_back(p.str());
                        while (p.eat(','));
                        p.eat(']');
                    }
                }
                else if (k == "sp")
                {
                    parse_objs(p, fr.sp, false);
                    fr.snap = true;
                }
                else if (k == "bx")
                {
                    parse_objs(p, fr.bx, true);
                    fr.snap = true;
                }
                else
                    p.skip();
            } while (p.eat(','));
        }
        if (has_f)
            out[fr.f] = std::move(fr);
    }
    return true;
}
