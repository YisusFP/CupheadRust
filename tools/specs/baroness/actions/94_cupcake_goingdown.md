# Accion 94: `BaronessLevelCupcake.GoingDown`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 182, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `GoingDown`

## Codigo C# exacto
```csharp
	private void GoingDown()
	{
		if (base.transform.position.y > (float)Level.Current.Ground + 120f)
		{
			if (xSpeed == 0f)
			{
				xSpeed = changeXSpeed;
			}
			Vector3 position = base.transform.position;
			position.y -= ySpeedDown * CupheadTime.FixedDelta * hitPauseCoefficient();
			base.transform.position = position;
		}
		else
		{
			Vector3 position2 = base.transform.position;
			position2.y = (float)Level.Current.Ground + 120f;
			base.transform.position = position2;
			isGoingDown = false;
		}
	}
```
