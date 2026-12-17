# Accion 168: `BaronessLevelJellybeans.beginning_offset_cr`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 117, base `AbstractProjectile`)
- **Metodos incluidos:** `beginning_offset_cr`

## Codigo C# exacto
```csharp
	private IEnumerator beginning_offset_cr()
	{
		YieldInstruction wait = new WaitForFixedUpdate();
		Vector3 pos = base.transform.position;
		Vector3 startPos = base.transform.position;
		velocity = properties.jumpSpeed;
		pos.y = base.transform.position.y;
		startPos.y = base.transform.position.y + 40f;
		originalPos = pos;
		base.transform.position = startPos;
		while (base.transform.position.y >= pos.y)
		{
			if (state == State.Run)
			{
				base.transform.AddPosition(0f, -100f * CupheadTime.FixedDelta * hitPauseCoefficient());
			}
			yield return wait;
		}
	}
```
