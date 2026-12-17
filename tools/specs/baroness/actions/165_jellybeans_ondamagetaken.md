# Accion 165: `BaronessLevelJellybeans.OnDamageTaken`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 79, base `AbstractProjectile`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	private void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		health -= info.damage;
		if (health < 0f && state != State.Dead)
		{
			state = State.Dead;
			GetComponent<Collider2D>().enabled = false;
			base.animator.Play((!Rand.Bool()) ? "Jellybean_Death_B" : "Jellybean_Death_A");
		}
	}
```
