# Accion 176: `BaronessLevelMiniBossBase.switchLayer_cr`

- **Archivo C#:** `BaronessLevelMiniBossBase.cs` (linea 69, base `AbstractCollidableObject`)
- **Metodos incluidos:** `switchLayer_cr`

## Codigo C# exacto
```csharp
	protected virtual IEnumerator switchLayer_cr(int layerswitch)
	{
		StartCoroutine(fade_color_cr());
		yield return CupheadTime.WaitForSeconds(this, 3f);
		base.gameObject.GetComponent<SpriteRenderer>().sortingLayerName = SpriteLayer.Enemies.ToString();
		base.gameObject.GetComponent<SpriteRenderer>().sortingOrder = 260;
	}
```
