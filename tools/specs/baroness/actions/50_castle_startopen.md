# Accion 50: `BaronessLevelCastle.StartOpen`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 277, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `StartOpen`

## Codigo C# exacto
```csharp
	public void StartOpen()
	{
		state = State.Open;
		StartCoroutine(open_cr());
	}
```
