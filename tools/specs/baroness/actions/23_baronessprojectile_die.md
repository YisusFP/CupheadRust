# Accion 23: `BaronessLevelBaronessProjectile.Die`

- **Archivo C#:** `BaronessLevelBaronessProjectile.cs` (linea 50, base `AbstractProjectile`)
- **Metodos incluidos:** `Die`

## Codigo C# exacto
```csharp
	protected override void Die()
	{
		deathFX.Create(base.transform.position);
		GetComponent<Collider2D>().enabled = false;
		GetComponent<SpriteRenderer>().enabled = false;
		FX.SetActive(false);
		StopAllCoroutines();
		base.Die();
	}
```
