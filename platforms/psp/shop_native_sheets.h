#pragma once
// GENERADO por platforms/psp/pack_shop.py. No editar a mano.
// La tienda de Porkrind. Los trozos de la tabla estan en pixeles de la pantalla, desde el pivote de cada dibujo.
constexpr int SHOP_NAT_PAGES = 15;
constexpr int SHOP_NAT_FRAMES = 699; // SHOP_SPR_FRAMES, SHOP_EXTRA_FRAMES, las letras y los botones
constexpr unsigned SHOP_NAT_TAB_BYTES = 16222u;
constexpr float SHOP_NAT_HUD = 1.21f; // el contador ya va a esta escala
// Letras de la pizarra: el primer dibujo de cada estilo, en el orden de BMF_GLYPHS_*, desde la pluma y la linea base.
constexpr int SHOP_NAT_NAME = 297;
constexpr float SHOP_NAT_NAME_SIZE = 41.5f;
constexpr int SHOP_NAT_SUB = 401;
constexpr float SHOP_NAT_SUB_SIZE = 32.0f;
constexpr int SHOP_NAT_DESC = 505;
constexpr float SHOP_NAT_DESC_SIZE = 23.7f;
constexpr int SHOP_NAT_HINT = 601;
constexpr float SHOP_NAT_HINT_SIZE = 22.0f;
constexpr int SHOP_NAT_CROSS = 697, SHOP_NAT_CIRCLE = 698;
