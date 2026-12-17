# Accion 162: `BaronessLevelJellybeans.Create`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 30, base `AbstractProjectile`)
- **Metodos incluidos:** `Create`

## Codigo C# exacto
```csharp
	public BaronessLevelJellybeans Create(LevelProperties.Baroness.Jellybeans properties, Vector3 pos, float speed, float health)
	{
		BaronessLevelJellybeans baronessLevelJellybeans = base.Create() as BaronessLevelJellybeans;
		baronessLevelJellybeans.properties = properties;
		baronessLevelJellybeans.speed = speed;
		baronessLevelJellybeans.health = health;
		baronessLevelJellybeans.transform.position = pos;
		return baronessLevelJellybeans;
	}
```
