# Accion 156: `BaronessLevelJawbreakerMini.Stop`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 184, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `Stop`

## Codigo C# exacto
```csharp
	public void Stop()
	{
		state = State.Dying;
		StopCoroutine(blink_cr());
		StopCoroutine(calculate_path_cr());
	}
```
