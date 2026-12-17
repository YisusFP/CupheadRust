# Accion 31: `BaronessLevelCandyCorn.switchLayer_cr`

- **Archivo C#:** `BaronessLevelCandyCorn.cs` (linea 118, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `switchLayer_cr`

## Codigo C# exacto
```csharp
	private IEnumerator switchLayer_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, 3f);
		base.gameObject.GetComponent<SpriteRenderer>().sortingLayerName = SpriteLayer.Enemies.ToString();
		base.gameObject.GetComponent<SpriteRenderer>().sortingOrder = 2;
	}
```
