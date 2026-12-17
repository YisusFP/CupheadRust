# Accion 15: `SlimeLevelSlime.inPunchPosition`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 369, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `inPunchPosition`

## Codigo C# exacto
```csharp
	private bool inPunchPosition()
	{
		if (playerToPunch == null || playerToPunch.IsDead)
		{
			playerToPunch = PlayerManager.GetNext();
		}
		return (playerToPunch.transform.position.x > base.transform.position.x && base.transform.position.x < punchMaxX && base.transform.position.x > punchMinX) || (playerToPunch.transform.position.x < base.transform.position.x && base.transform.position.x > 0f - punchMaxX && base.transform.position.x < 0f - punchMinX);
	}
```
