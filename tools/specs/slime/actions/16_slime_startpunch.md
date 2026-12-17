# Accion 16: `SlimeLevelSlime.StartPunch`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 378, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `StartPunch`

## Codigo C# exacto
```csharp
	public void StartPunch()
	{
		state = State.Punch;
		StartCoroutine(punch_cr());
	}
```
