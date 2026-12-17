# Accion 85: `BaronessLevelCastle.final_shoot_cr`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 815, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `final_shoot_cr`
- **Parametros/Clips referenciados en C#:** `Toss`

## Codigo C# exacto
```csharp
	private IEnumerator final_shoot_cr()
	{
		LevelProperties.Baroness.BaronessVonBonbon p = base.properties.CurrentState.baronessVonBonbon;
		string[] headString = p.finalProjectileHeadToss.Split(',');
		int headIndex = UnityEngine.Random.Range(0, headString.Length);
		yield return CupheadTime.WaitForSeconds(this, base.properties.CurrentState.baronessVonBonbon.finalProjectileInitialDelay);
		while (true)
		{
			if (headString[headIndex][0] == 'H')
			{
				base.animator.SetBool("Toss", true);
				yield return CupheadTime.WaitForSeconds(this, base.properties.CurrentState.baronessVonBonbon.finalProjectileAttackDelayRange.RandomFloat());
			}
			else
			{
				string[] delayString = headString[headIndex].Split(':');
				yield return CupheadTime.WaitForSeconds(this, Parser.FloatParse(delayString[1]));
			}
			headIndex = (headIndex + 1) % headString.Length;
			yield return null;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Chase`** -> clip `anim_level_baroness_castle_chase` (0.8750s, loop=True, fps=24, speed=1)
  - Eventos: 0.4583s `OpenTeeth`, 0.6667s `CloseTeeth`
  - Collider `CastleBlack` `localPosition`: 0.0000s:(-0.4,-0.2) -> 0.8333s:(-0.4,-0.2)
  - Sprites: 336 cuadros: castle_chase_a_0001 .. top_baroness_chase_0021
- **Estado `Castle_Toss`** -> clip `anim_level_baroness_castle_head_toss` (1.7500s, loop=True, fps=24, speed=1)
  - Eventos: 0.4583s `OpenTeeth`, 0.6667s `CloseTeeth`, 0.7917s `FireHead`
  - Collider `CastleBlack` `localPosition`: 0.0000s:(-0.4,-0.2) -> 1.7083s:(-0.4,-0.2)
  - Sprites: 672 cuadros: castle_chase_c_0001 .. castle_teeth_0021
- **Transiciones:**
  - `Castle_Chase` -> `Castle_Toss` [exit=1.0000] si Toss(1:0)
  - `Castle_Toss` -> `Castle_Chase` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_the_baroness`
- **Estado `Baroness_Shoot`** -> clip `anim_level_baroness_baroness_shoot` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `ShootCounter`
  - Sprites: 20 cuadros: baroness_shoot_0019 .. baroness_shoot_0028
