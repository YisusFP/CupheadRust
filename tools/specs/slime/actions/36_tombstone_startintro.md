# Accion 36: `SlimeLevelTombstone.StartIntro`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 121, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `StartIntro`

## Codigo C# exacto
```csharp
	public void StartIntro(float x)
	{
		state = State.Intro;
		base.transform.SetPosition(x);
		offsetIndex = UnityEngine.Random.Range(0, base.properties.CurrentState.tombstone.attackOffsetString.Length);
		Collider2D[] components = GetComponents<Collider2D>();
		foreach (Collider2D collider2D in components)
		{
			collider2D.enabled = true;
		}
		base.properties.OnBossDeath += OnBossDeath;
		GetComponent<LevelBossDeathExploder>().enabled = true;
		StartCoroutine(intro_cr());
	}
```
