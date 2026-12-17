# Accion 04: `BaronessLevel.OnStateChanged`

- **Archivo C#:** `BaronessLevel.cs` (linea 252, base `Level`)
- **Metodos incluidos:** `OnStateChanged`

## Codigo C# exacto
```csharp
	protected override void OnStateChanged()
	{
		base.OnStateChanged();
		if (properties.CurrentState.stateName == LevelProperties.Baroness.States.Chase)
		{
			StopAllCoroutines();
			StartCoroutine(chase_cr());
		}
	}
```
