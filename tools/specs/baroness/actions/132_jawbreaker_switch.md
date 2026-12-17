# Accion 132: `BaronessLevelJawbreaker.switch_cr`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 82, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `switch_cr`

## Codigo C# exacto
```csharp
	private IEnumerator switch_cr()
	{
		StartCoroutine(fade_color_cr());
		yield return CupheadTime.WaitForSeconds(this, 3f);
		sprite.GetComponent<SpriteRenderer>().sortingLayerName = SpriteLayer.Enemies.ToString();
		sprite.GetComponent<SpriteRenderer>().sortingOrder = 251;
	}
```
