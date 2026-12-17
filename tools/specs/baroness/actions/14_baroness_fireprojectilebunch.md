# Accion 14: `BaronessLevelBaroness.FireProjectileBunch`

- **Archivo C#:** `BaronessLevelBaroness.cs` (linea 97, base `AbstractCollidableObject`)
- **Metodos incluidos:** `FireProjectileBunch`
- **AudioManager:** `level_baroness_gun_fire`
- **Parametros/Clips referenciados en C#:** `level_baroness_gun_fire`

## Codigo C# exacto
```csharp
	private void FireProjectileBunch()
	{
		AudioManager.Play("level_baroness_gun_fire");
		AbstractPlayerController next = PlayerManager.GetNext();
		float x = next.transform.position.x - base.transform.position.x;
		float y = next.transform.position.y - base.transform.position.y;
		float pointAt = Mathf.Atan2(y, x) * 57.29578f;
		BaronessLevelBaronessProjectileBunch baronessLevelBaronessProjectileBunch = Object.Instantiate(baronessProjectileBunch);
		baronessLevelBaronessProjectileBunch.Init(baronessProjectileShootPoint.position, properties.CurrentState.baronessVonBonbon.projectileSpeed, pointAt, properties.CurrentState.baronessVonBonbon, parent);
	}
```
