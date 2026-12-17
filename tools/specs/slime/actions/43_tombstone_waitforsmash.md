# Accion 43: `SlimeLevelTombstone.waitForSmash_cr`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 248, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `waitForSmash_cr`

## Codigo C# exacto
```csharp
	private IEnumerator waitForSmash_cr()
	{
		float timeUntilAttack = base.properties.CurrentState.tombstone.attackDelay.RandomFloat();
		yield return CupheadTime.WaitForSeconds(this, timeUntilAttack);
		wantsToSmash = true;
	}
```
