# Accion 04: `ShmupTutorialLevel.shmuptutorialPattern_cr`

- **Archivo C#:** `ShmupTutorialLevel.cs` (linea 74, base `Level`)
- **Metodos incluidos:** `shmuptutorialPattern_cr`

## Codigo C# exacto
```csharp
	private IEnumerator shmuptutorialPattern_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, 1f);
		while (true)
		{
			yield return StartCoroutine(nextPattern_cr());
			yield return null;
		}
	}
```
