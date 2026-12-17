# Accion 26: `SlimeLevelSlime.Explode`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 509, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `Explode`

## Codigo C# exacto
```csharp
	public void Explode()
	{
		explosionPrefab.Create(base.transform.position);
		Object.Destroy(base.gameObject);
	}
```
