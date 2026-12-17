# Accion 95: `BaronessLevelCupcake.BoundaryCheck`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 203, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `BoundaryCheck`

## Codigo C# exacto
```csharp
	private void BoundaryCheck()
	{
		if (base.transform.position.x < -540f && !isGoingRight)
		{
			xSpeed = 0f;
			base.transform.SetScale(-1f, 1f, 1f);
			isGoingRight = true;
		}
		else if (base.transform.position.x > 540f && isGoingRight)
		{
			xSpeed = 0f;
			base.transform.SetScale(1f, 1f, 1f);
			isGoingRight = false;
		}
		else
		{
			xSpeed = changeXSpeed;
		}
	}
```
