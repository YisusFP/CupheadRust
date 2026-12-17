# Accion 10: `SlimeLevelSlime.StartJump`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 192, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `StartJump`

## Codigo C# exacto
```csharp
	public void StartJump()
	{
		state = State.Jump;
		StartCoroutine(jump_cr());
	}
```
