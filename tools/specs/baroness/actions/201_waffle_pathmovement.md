# Accion 201: `BaronessLevelWaffle.PathMovement`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 235, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `PathMovement`

## Codigo C# exacto
```csharp
	private void PathMovement()
	{
		angle += speed * CupheadTime.FixedDelta * hitPauseCoefficient();
		Vector3 vector = new Vector3((0f - Mathf.Sin(angle)) * loopSize, 0f, 0f);
		Vector3 vector2 = new Vector3(0f, Mathf.Cos(angle) * loopSize, 0f);
		base.transform.position = pivotPoint.position;
		base.transform.position += vector + vector2;
	}
```
