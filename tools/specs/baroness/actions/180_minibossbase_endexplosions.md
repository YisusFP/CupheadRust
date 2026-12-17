# Accion 180: `BaronessLevelMiniBossBase.EndExplosions`

- **Archivo C#:** `BaronessLevelMiniBossBase.cs` (linea 104, base `AbstractCollidableObject`)
- **Metodos incluidos:** `EndExplosions`

## Codigo C# exacto
```csharp
	protected virtual void EndExplosions()
	{
		if (GetComponent<LevelBossDeathExploder>() != null)
		{
			GetComponent<LevelBossDeathExploder>().StopExplosions();
		}
	}
```
