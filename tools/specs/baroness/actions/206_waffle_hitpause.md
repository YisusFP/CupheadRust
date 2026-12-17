# Accion 206: `BaronessLevelWaffle.hitPause`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 314, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `hitPause`

## Codigo C# exacto
```csharp
	private void hitPause(int i)
	{
		if (diagonalPieces[i].wafflepiece.GetComponent<DamageReceiver>().IsHitPaused || straightPieces[i].wafflepiece.GetComponent<DamageReceiver>().IsHitPaused)
		{
			pauseValue = 0f;
		}
		else
		{
			pauseValue = 1f;
		}
	}
```
