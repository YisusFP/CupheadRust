# Accion 02: `BaronessLevel.update_current_boss_cr`

- **Archivo C#:** `BaronessLevel.cs` (linea 176, base `Level`)
- **Metodos incluidos:** `update_current_boss_cr`

## Codigo C# exacto
```csharp
	private IEnumerator update_current_boss_cr()
	{
		while (properties.CurrentState.stateName != LevelProperties.Baroness.States.Chase)
		{
			while (BaronessLevelCastle.CURRENT_MINI_BOSS == currentMiniBoss && BaronessLevelCastle.CURRENT_MINI_BOSS != null)
			{
				yield return null;
			}
			currentMiniBoss = BaronessLevelCastle.CURRENT_MINI_BOSS;
			if (currentMiniBoss != null)
			{
				currentMiniBoss.OnDamageTakenEvent += base.timeline.DealDamage;
			}
			yield return null;
		}
	}
```
