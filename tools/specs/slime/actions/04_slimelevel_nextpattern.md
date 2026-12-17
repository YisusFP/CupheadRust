# Accion 04: `SlimeLevel.nextPattern_cr`

- **Archivo C#:** `SlimeLevel.cs` (linea 162, base `Level`)
- **Metodos incluidos:** `nextPattern_cr`

## Codigo C# exacto
```csharp
	private IEnumerator nextPattern_cr()
	{
		if (properties.CurrentState.NextPattern == LevelProperties.Slime.Pattern.Jump)
		{
			yield return null;
		}
		else
		{
			yield return CupheadTime.WaitForSeconds(this, 1f);
		}
	}
```
