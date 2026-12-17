# Accion 64: `BaronessLevelCastle.StartDeathEasy`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 568, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `StartDeathEasy`

## Codigo C# exacto
```csharp
	private void StartDeathEasy()
	{
		StopAllCoroutines();
		state = State.Dead;
		StartCoroutine(death_easy_cr());
	}
```
