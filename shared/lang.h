#pragma once
#include <cstdint>

// Textos por idioma. El ingles vive en el codigo y es la clave: tr("EXIT") devuelve la traduccion
// del idioma activo o la misma frase si no hay (idioma ingles, archivo ausente o frase sin traducir).
// Los archivos assets/text_<idioma>.bin los genera el instalador a partir de los textos del juego
// de Steam y de recetas/textos. Un idioma nuevo es una fila en LANGS (lang.cpp) y su archivo.
uint8_t lang_current();
void lang_set(uint8_t language); // MenuState.language. Lee el archivo solo cuando cambia.
const char *tr(const char *english);

// Mayusculas byte a byte para ASCII y Latin-1 en UTF-8 (a-acento, enie...).
inline unsigned char upper_byte(unsigned char prev, unsigned char c)
{
    if (c >= 'a' && c <= 'z')
        return (unsigned char)(c - 32);
    if (prev == 0xC3 && c >= 0xA0 && c <= 0xBE && c != 0xB7)
        return (unsigned char)(c - 32);
    return c;
}

template <class Text> inline void upper_text(Text &text)
{
    unsigned char prev = 0;
    for (char &ch : text)
    {
        const unsigned char c = (unsigned char)ch;
        ch = (char)upper_byte(prev, c);
        prev = c;
    }
}
