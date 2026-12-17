# Accion 39: `SlimeLevelTombstone.StartMove`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 164, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `StartMove`

## Codigo C# exacto
```csharp
	private void StartMove()
	{
		state = State.Move;
		wantsToSmash = false;
		StartCoroutine(move_cr());
		StartCoroutine(waitForSmash_cr());
	}
```
