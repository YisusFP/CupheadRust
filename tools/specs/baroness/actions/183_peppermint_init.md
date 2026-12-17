# Accion 183: `BaronessLevelPeppermint.Init`

- **Archivo C#:** `BaronessLevelPeppermint.cs` (linea 33, base `ParrySwitch`)
- **Metodos incluidos:** `Init`
- **AudioManager:** `level_baroness_candy_roll`
- **Parametros/Clips referenciados en C#:** `level_baroness_candy_roll`

## Codigo C# exacto
```csharp
	public void Init(Vector2 pos, float speed)
	{
		base.transform.position = pos;
		this.speed = speed;
		AudioManager.Play("level_baroness_candy_roll");
		StartCoroutine(fade_color_cr());
		StartCoroutine(move_cr());
	}
```
