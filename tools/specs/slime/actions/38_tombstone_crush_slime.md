# Accion 38: `SlimeLevelTombstone.crush_slime_cr`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 147, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `crush_slime_cr`

## Codigo C# exacto
```csharp
	private IEnumerator crush_slime_cr()
	{
		while (base.transform.position.y > 70f)
		{
			yield return null;
		}
		bigSlime.Explode();
		if (SlimeLevelSlime.TINIES)
		{
			SlimeLevelTinySlime slimeLevelTinySlime = UnityEngine.Object.Instantiate(tinySlime);
			SlimeLevelTinySlime slimeLevelTinySlime2 = UnityEngine.Object.Instantiate(tinySlime);
			slimeLevelTinySlime.Init(dust.transform.position, base.properties.CurrentState.tombstone, true, this);
			slimeLevelTinySlime2.Init(dust.transform.position, base.properties.CurrentState.tombstone, false, this);
		}
		CupheadLevelCamera.Current.Shake(20f, 0.7f);
	}
```
