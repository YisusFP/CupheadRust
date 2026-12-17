# Accion 05: `BaronessLevel.OnLevelStart`

- **Archivo C#:** `BaronessLevel.cs` (linea 262, base `Level`)
- **Metodos incluidos:** `OnLevelStart`

## Codigo C# exacto
```csharp
	protected override void OnLevelStart()
	{
		StartCoroutine(baronessPattern_cr());
	}
```
