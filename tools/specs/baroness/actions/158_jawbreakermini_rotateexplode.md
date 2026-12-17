# Accion 158: `BaronessLevelJawbreakerMini.RotateExplode`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 196, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `RotateExplode`

## Codigo C# exacto
```csharp
	private void RotateExplode()
	{
		float z = Random.Range(0, 360);
		base.transform.rotation = Quaternion.Euler(0f, 0f, z);
	}
```
