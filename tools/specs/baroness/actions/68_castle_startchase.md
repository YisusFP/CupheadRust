# Accion 68: `BaronessLevelCastle.StartChase`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 635, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `StartChase`

## Codigo C# exacto
```csharp
	public void StartChase()
	{
		StopAllCoroutines();
		StartCoroutine(chase_intro_cr());
	}
```
