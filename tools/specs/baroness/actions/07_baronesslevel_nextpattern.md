# Accion 07: `BaronessLevel.nextPattern_cr`

- **Archivo C#:** `BaronessLevel.cs` (linea 288, base `Level`)
- **Metodos incluidos:** `nextPattern_cr`

## Codigo C# exacto
```csharp
	private IEnumerator nextPattern_cr()
	{
		if (properties.CurrentState.NextPattern == LevelProperties.Baroness.Pattern.Default)
		{
			yield return null;
		}
		else
		{
			yield return CupheadTime.WaitForSeconds(this, 1f);
		}
	}
```
