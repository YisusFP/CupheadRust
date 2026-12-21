"""Editor visual de niveles custom (LevelKit). Se abre con: python -m tools.level_editor [nivel.json|nivel.chlvl]

Sin ventana (los usan las pruebas): `poses` (donde esta cada cosa en un instante), `lanes` (carriles de la linea de
tiempo), `schema` (campos y tablas, sacados de chlvl.py), `model` (documento, archivos y deshacer), `scene` (que se
dibuja, que se toca y como se arrastra) y `session` (seleccion, fase, tiempo y ordenes).
Con ventana (tkinter): `theme`, `canvas`, `timeline`, `forms`, `inspector` y `app`.
"""
