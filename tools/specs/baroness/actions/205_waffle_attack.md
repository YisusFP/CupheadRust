# Accion 205: `BaronessLevelWaffle.attack_cr`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 298, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `attack_cr`
- **Parametros/Clips referenciados en C#:** `Continue`, `Waffle_Tuck_Start`

## Codigo C# exacto
```csharp
	private IEnumerator attack_cr()
	{
		if (!isDead)
		{
			base.animator.Play("Waffle_Tuck_Start");
			GetComponent<Collider2D>().enabled = false;
			float randomValue = UnityEngine.Random.Range(0, 2);
			diagFirst = randomValue == 0f;
			yield return CupheadTime.WaitForSeconds(this, properties.anticipation);
			base.animator.SetTrigger("Continue");
			StartCoroutine(waffle_pieces((!diagFirst) ? straightPieces : diagonalPieces, true));
			yield return CupheadTime.WaitForSeconds(this, properties.explodeTwoDuration);
			StartCoroutine(waffle_pieces((!diagFirst) ? diagonalPieces : straightPieces, false));
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_waffle`
- **Estado `Waffle_Tuck_Start`** -> clip `anim_level_baroness_waffle_tuck_start` (0.3750s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SoundWaffleExplode`
  - Sprites: 18 cuadros: waffle_tuck_0001 .. waffle_tuck_0010
- **Estado `Waffle_Tuck_Loop`** -> clip `anim_level_baroness_waffle_tuck_loop` (0.0833s, loop=True, fps=24, speed=1)
  - Sprites: 4 cuadros: waffle_tuck_0011, waffle_tuck_0012, waffle_tuck_0011, waffle_tuck_0012
- **Transiciones:**
  - `Waffle_Tuck_Start` -> `Waffle_Tuck_Loop` [exit=0.3333] si (sin condicion)
