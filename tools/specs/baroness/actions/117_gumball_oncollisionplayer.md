# Accion 117: `BaronessLevelGumball.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelGumball.cs` (linea 118, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `OnCollisionPlayer`

## Codigo C# exacto
```csharp
	protected override void OnCollisionPlayer(GameObject hit, CollisionPhase phase)
	{
		base.OnCollisionPlayer(hit, phase);
		if (phase != CollisionPhase.Exit)
		{
			damageDealer.DealDamage(hit);
		}
	}
```
