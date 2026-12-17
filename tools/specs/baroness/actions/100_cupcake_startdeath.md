# Accion 100: `BaronessLevelCupcake.StartDeath`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 287, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `StartDeath`

## Codigo C# exacto
```csharp
	private void StartDeath()
	{
		StopAllCoroutines();
		StartCoroutine(death_cr());
	}
```
