# Accion 197: `BaronessLevelWaffle.enter_cr`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 172, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `enter_cr`

## Codigo C# exacto
```csharp
	private IEnumerator enter_cr()
	{
		YieldInstruction wait = new WaitForFixedUpdate();
		originalPivotPos = pivotPoint.transform.position;
		if (pathA)
		{
			startPos = pivotPoint.position + Vector3.right * loopSize;
			angle = -(float)Math.PI / 2f;
		}
		else
		{
			startPos = pivotPoint.position + Vector3.down * loopSize;
			angle = (float)Math.PI;
			speed = 0f - speed;
		}
		while (base.transform.position != startPos)
		{
			base.transform.position = Vector3.MoveTowards(base.transform.position, startPos, properties.movementSpeed * 300f * CupheadTime.FixedDelta);
			yield return wait;
		}
		StartCircle();
		yield return null;
	}
```
