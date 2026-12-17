# Accion 37: `BaronessLevelCandyCorn.StartDeath`

- **Archivo C#:** `BaronessLevelCandyCorn.cs` (linea 259, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `StartDeath`

## Codigo C# exacto
```csharp
	private void StartDeath()
	{
		state = State.Dying;
		StopAllCoroutines();
		StartCoroutine(death_cr());
	}
```
