# Accion 198: `BaronessLevelWaffle.StartCircle`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 196, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `StartCircle`

## Codigo C# exacto
```csharp
	private void StartCircle()
	{
		state = State.Move;
		StartCoroutine(circle_cr());
		StartCoroutine(check_attack_cr());
	}
```
