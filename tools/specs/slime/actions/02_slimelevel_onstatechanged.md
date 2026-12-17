# Accion 02: `SlimeLevel.OnStateChanged`

- **Archivo C#:** `SlimeLevel.cs` (linea 123, base `Level`)
- **Metodos incluidos:** `OnStateChanged`

## Codigo C# exacto
```csharp
	protected override void OnStateChanged()
	{
		base.OnStateChanged();
		if (properties.CurrentState.stateName == LevelProperties.Slime.States.BigSlime)
		{
			reachedBigSlimeState = true;
			StopAllCoroutines();
			smallSlime.Transform();
		}
		else if (properties.CurrentState.stateName == LevelProperties.Slime.States.Tombstone)
		{
			StopAllCoroutines();
			bigSlime.DeathTransform();
		}
		if (!reachedBigSlimeState)
		{
			smallSlime.CurrentPropertyState = properties.CurrentState;
		}
		bigSlime.CurrentPropertyState = properties.CurrentState;
	}
```
