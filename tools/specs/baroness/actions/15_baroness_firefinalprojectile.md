# Accion 15: `BaronessLevelBaroness.FireFinalProjectile`

- **Archivo C#:** `BaronessLevelBaroness.cs` (linea 108, base `AbstractCollidableObject`)
- **Metodos incluidos:** `FireFinalProjectile`

## Codigo C# exacto
```csharp
	public void FireFinalProjectile()
	{
		AbstractPlayerController next = PlayerManager.GetNext();
		BaronessLevelFollowingProjectile baronessLevelFollowingProjectile = Object.Instantiate(baronessFollowProjectile);
		baronessLevelFollowingProjectile.Init(baronessTossPoint.position, next.transform.position, properties.CurrentState.baronessVonBonbon, next, parent);
	}
```
