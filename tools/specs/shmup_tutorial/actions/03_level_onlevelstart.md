# Accion 03: `ShmupTutorialLevel.OnLevelStart`

- **Archivo C#:** `ShmupTutorialLevel.cs` (linea 69, base `Level`)
- **Metodos incluidos:** `OnLevelStart`

## Codigo C# exacto
```csharp
	protected override void OnLevelStart()
	{
		StartCoroutine(shmuptutorialPattern_cr());
	}
```
