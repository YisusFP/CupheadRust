# Accion 26: `BaronessLevelBaronessProjectileBunch.scale_up_cr`

- **Archivo C#:** `BaronessLevelBaronessProjectileBunch.cs` (linea 58, base `AbstractProjectile`)
- **Metodos incluidos:** `scale_up_cr`

## Codigo C# exacto
```csharp
	private IEnumerator scale_up_cr()
	{
		float t = 0f;
		float time = 0.3f;
		base.transform.SetScale(0f, 0f, 0f);
		while (t < time)
		{
			t += CupheadTime.FixedDelta;
			base.transform.SetScale(t / time, t / time, t / time);
			yield return new WaitForFixedUpdate();
		}
		yield return null;
	}
```
