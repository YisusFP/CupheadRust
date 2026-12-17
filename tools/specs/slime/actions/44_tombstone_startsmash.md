# Accion 44: `SlimeLevelTombstone.StartSmash`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 255, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `StartSmash`

## Codigo C# exacto
```csharp
	private void StartSmash()
	{
		state = State.Smash;
		StartCoroutine(smash_cr());
	}
```
