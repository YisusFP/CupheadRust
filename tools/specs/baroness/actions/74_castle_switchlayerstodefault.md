# Accion 74: `BaronessLevelCastle.SwitchLayersToDefault`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 716, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `SwitchLayersToDefault`

## Codigo C# exacto
```csharp
	private void SwitchLayersToDefault()
	{
		baronessPhase2.gameObject.GetComponent<SpriteRenderer>().sortingLayerName = "Default";
		baronessPhase2.gameObject.GetComponent<SpriteRenderer>().sortingOrder = 0;
		blackCastleHole.gameObject.GetComponent<SpriteRenderer>().sortingLayerName = "Default";
		blackCastleHole.gameObject.GetComponent<SpriteRenderer>().sortingOrder = 1;
		base.gameObject.GetComponent<SpriteRenderer>().sortingLayerName = "Default";
		base.gameObject.GetComponent<SpriteRenderer>().sortingOrder = 2;
		castlePhase2TopLayer.gameObject.GetComponent<SpriteRenderer>().sortingLayerName = "Default";
		castlePhase2TopLayer.gameObject.GetComponent<SpriteRenderer>().sortingOrder = 5;
	}
```
