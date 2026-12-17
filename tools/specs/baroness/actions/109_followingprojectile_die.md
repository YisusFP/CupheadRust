# Accion 109: `BaronessLevelFollowingProjectile.Die`

- **Archivo C#:** `BaronessLevelFollowingProjectile.cs` (linea 103, base `AbstractProjectile`)
- **Metodos incluidos:** `Die`

## Codigo C# exacto
```csharp
	protected override void Die()
	{
		GetComponent<SpriteRenderer>().enabled = false;
		GetComponent<Collider2D>().enabled = false;
		base.Die();
	}
```
