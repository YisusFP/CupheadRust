# Accion 142: `BaronessLevelJawbreaker.StartDeath`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 244, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `StartDeath`

## Codigo C# exacto
```csharp
	public void StartDeath()
	{
		state = State.Explode;
		StartCoroutine(dying_cr());
	}
```
