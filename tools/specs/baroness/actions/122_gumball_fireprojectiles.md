# Accion 122: `BaronessLevelGumball.fireProjectiles`

- **Archivo C#:** `BaronessLevelGumball.cs` (linea 251, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `fireProjectiles`

## Codigo C# exacto
```csharp
	private void fireProjectiles()
	{
		Vector2 zero = Vector2.zero;
		float num = ((!movingLeft) ? 200 : (-200));
		zero.y = properties.velocityY.RandomFloat();
		zero.x = properties.velocityX.RandomFloat() + num;
		projectilePrefabs[Random.Range(0, projectilePrefabs.Length - 1)].Create(projectileRoot.position, zero, properties.gravity);
	}
```
