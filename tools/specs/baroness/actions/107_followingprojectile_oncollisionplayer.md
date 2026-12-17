# Accion 107: `BaronessLevelFollowingProjectile.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelFollowingProjectile.cs` (linea 58, base `AbstractProjectile`)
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
