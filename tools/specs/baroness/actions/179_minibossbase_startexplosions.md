# Accion 179: `BaronessLevelMiniBossBase.StartExplosions`

- **Archivo C#:** `BaronessLevelMiniBossBase.cs` (linea 96, base `AbstractCollidableObject`)
- **Metodos incluidos:** `StartExplosions`

## Codigo C# exacto
```csharp
	protected virtual void StartExplosions()
	{
		if (GetComponent<LevelBossDeathExploder>() != null)
		{
			GetComponent<LevelBossDeathExploder>().StartExplosion();
		}
	}
```
