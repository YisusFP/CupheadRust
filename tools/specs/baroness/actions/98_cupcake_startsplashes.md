# Accion 98: `BaronessLevelCupcake.StartSplashes`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 246, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `StartSplashes`

## Codigo C# exacto
```csharp
	private void StartSplashes()
	{
		StartCoroutine(splash_cr(true, deathRoot.transform.position.x));
		StartCoroutine(splash_cr(false, deathRoot.transform.position.x));
	}
```
