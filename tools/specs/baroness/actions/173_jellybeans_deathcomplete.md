# Accion 173: `BaronessLevelJellybeans.DeathComplete`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 206, base `AbstractProjectile`)
- **Metodos incluidos:** `DeathComplete`
- **AudioManager:** `level_baroness_jellybean_death`
- **Parametros/Clips referenciados en C#:** `level_baroness_jellybean_death`

## Codigo C# exacto
```csharp
	private void DeathComplete()
	{
		explosion.Create(base.transform.position);
		AudioManager.Play("level_baroness_jellybean_death");
		emitAudioFromObject.Add("level_baroness_jellybean_death");
		Object.Destroy(base.gameObject);
	}
```
