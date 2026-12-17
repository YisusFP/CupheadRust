# Accion 10: `BaronessLevelBaroness.getProperties`

- **Archivo C#:** `BaronessLevelBaroness.cs` (linea 73, base `AbstractCollidableObject`)
- **Metodos incluidos:** `getProperties`

## Codigo C# exacto
```csharp
	public void getProperties(LevelProperties.Baroness properties, float health, BaronessLevelCastle parent)
	{
		this.properties = properties;
		maxHealth = health;
		this.parent = parent;
		health = maxHealth;
	}
```
