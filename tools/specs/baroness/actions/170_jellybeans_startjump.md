# Accion 170: `BaronessLevelJellybeans.StartJump`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 155, base `AbstractProjectile`)
- **Metodos incluidos:** `StartJump`

## Codigo C# exacto
```csharp
	private void StartJump()
	{
		state = State.Jump;
		StartCoroutine(jump_cr());
	}
```
