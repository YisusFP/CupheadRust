# Accion 129: `BaronessLevelGumballProjectile.spawn_trail_cr`

- **Archivo C#:** `BaronessLevelGumballProjectile.cs` (linea 62, base `AbstractProjectile`)
- **Metodos incluidos:** `spawn_trail_cr`

## Codigo C# exacto
```csharp
	private IEnumerator spawn_trail_cr()
	{
		while (true)
		{
			yield return null;
			trail.Create(base.transform.position);
			yield return CupheadTime.WaitForSeconds(this, 0.2f);
		}
	}
```
