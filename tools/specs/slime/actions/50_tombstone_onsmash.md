# Accion 50: `SlimeLevelTombstone.OnSmash`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 296, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `OnSmash`

## Codigo C# exacto
```csharp
	private void OnSmash()
	{
		CupheadLevelCamera.Current.Shake(30f, 0.7f);
		smashDustFrontPrefab.Create(base.transform.position);
		smashDustBackPrefab.Create(base.transform.position);
	}
```
