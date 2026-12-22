"""Editor visual de niveles custom (LevelKit). Se abre con: python -m tools.level_editor [nivel.json|nivel.chlvl]

Sin ventana (los usan las pruebas): `poses` (donde esta cada cosa en un instante), `lanes` (carriles de la linea de
tiempo), `schema` (campos y tablas, sacados de chlvl.py), `model` (documento, archivos y deshacer), `scene` (que se
dibuja, que se toca y como se arrastra), `reach` (hasta donde llega un salto), `simulate` (corre el motor real,
core/examples/sim_chlvl.rs), `trace` (la partida que devuelve), `play` (abre el juego de PC con el nivel) y `session`
(seleccion, fase, tiempo, simulacion y ordenes).
Con ventana (tkinter): `theme`, `canvas`, `timeline`, `forms`, `inspector`, `simpanel` y `app`.
"""
