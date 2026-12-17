# Accion 06: `ShmupTutorialLevel.nextPattern_cr`

- **Archivo C#:** `ShmupTutorialLevel.cs` (linea 90, base `Level`)
- **Metodos incluidos:** `nextPattern_cr`

## Codigo C# exacto
```csharp
	private IEnumerator nextPattern_cr()
	{
		if (properties.CurrentState.NextPattern == LevelProperties.ShmupTutorial.Pattern.Default)
		{
			yield return null;
		}
		else
		{
			yield return CupheadTime.WaitForSeconds(this, 1f);
		}
	}
```
