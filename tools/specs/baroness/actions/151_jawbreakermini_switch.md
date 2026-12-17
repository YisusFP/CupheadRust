# Accion 151: `BaronessLevelJawbreakerMini.switch_cr`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 123, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `switch_cr`

## Codigo C# exacto
```csharp
	private IEnumerator switch_cr()
	{
		StartCoroutine(fade_color_cr());
		yield return CupheadTime.WaitForSeconds(this, 3f);
		sprite.GetComponent<SpriteRenderer>().sortingLayerName = SpriteLayer.Enemies.ToString();
		sprite.GetComponent<SpriteRenderer>().sortingOrder = 250;
	}
```
