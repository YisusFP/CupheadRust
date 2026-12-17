# Accion 190: `BaronessLevelPlatform.getProperties`

- **Archivo C#:** `BaronessLevelPlatform.cs` (linea 17, base `PlatformingLevelPlatformSag`)
- **Metodos incluidos:** `getProperties`

## Codigo C# exacto
```csharp
	public void getProperties(LevelProperties.Baroness.Platform properties)
	{
		this.properties = properties;
		Vector3 position = base.transform.position;
		position.y = properties.YPosition;
		base.transform.position = position;
		maxCounter = Random.Range(4, 9);
		StartCoroutine(move_cr());
	}
```
