# Accion 01: `SlimeLevel.OnLevelStart`

- **Archivo C#:** `SlimeLevel.cs` (linea 117, base `Level`)
- **Metodos incluidos:** `OnLevelStart`

## Codigo C# exacto
```csharp
	protected override void OnLevelStart()
	{
		smallSlime.IntroContinue();
		StartCoroutine(slimePattern_cr());
	}
```
