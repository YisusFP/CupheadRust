# Accion 41: `SlimeLevelTombstone.DustDirection`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 236, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `DustDirection`

## Codigo C# exacto
```csharp
	private void DustDirection()
	{
		dirt.SetScale((direction == Direction.Right) ? 1 : (-1));
		dust.SetScale((direction != Direction.Right) ? 1 : (-1));
		dust2.SetScale((direction == Direction.Right) ? 1 : (-1));
	}
```
