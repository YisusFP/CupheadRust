# Accion 66: `BaronessLevelCastle.StartDeath`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 603, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `StartDeath`

## Codigo C# exacto
```csharp
	private void StartDeath()
	{
		StopAllCoroutines();
		StartCoroutine(death_cr());
	}
```
