# Accion 21: `SlimeLevelSlime.DeathTransform`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 435, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `DeathTransform`

## Codigo C# exacto
```csharp
	public void DeathTransform()
	{
		if (state != State.Dying)
		{
			base.properties.OnBossDeath -= OnBossDeath;
			if (inAir)
			{
				dieOnLand = true;
			}
			else
			{
				Die(false);
			}
		}
		StartCoroutine(transformToTombstone_cr());
	}
```
