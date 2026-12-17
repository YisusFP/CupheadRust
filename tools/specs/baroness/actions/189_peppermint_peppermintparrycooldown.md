# Accion 189: `BaronessLevelPeppermint.peppermintParryCooldown_cr`

- **Archivo C#:** `BaronessLevelPeppermint.cs` (linea 93, base `ParrySwitch`)
- **Metodos incluidos:** `peppermintParryCooldown_cr`

## Codigo C# exacto
```csharp
	private IEnumerator peppermintParryCooldown_cr()
	{
		float t = 0f;
		while (t < coolDown)
		{
			t += (float)CupheadTime.Delta;
			yield return null;
		}
		base.IsParryable = true;
		yield return null;
	}
```
