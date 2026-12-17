# Accion 03: `SlimeLevel.slimePattern_cr`

- **Archivo C#:** `SlimeLevel.cs` (linea 152, base `Level`)
- **Metodos incluidos:** `slimePattern_cr`

## Codigo C# exacto
```csharp
	private IEnumerator slimePattern_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, 1f);
		while (true)
		{
			yield return StartCoroutine(nextPattern_cr());
			yield return null;
		}
	}
```
