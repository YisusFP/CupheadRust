# Accion 164: `BaronessLevelJellybeans.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 61, base `AbstractProjectile`)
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
