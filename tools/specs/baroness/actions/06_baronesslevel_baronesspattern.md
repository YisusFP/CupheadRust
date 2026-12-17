# Accion 06: `BaronessLevel.baronessPattern_cr`

- **Archivo C#:** `BaronessLevel.cs` (linea 278, base `Level`)
- **Metodos incluidos:** `baronessPattern_cr`

## Codigo C# exacto
```csharp
	private IEnumerator baronessPattern_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, 1f);
		while (true)
		{
			yield return StartCoroutine(nextPattern_cr());
			yield return null;
		}
	}
```
