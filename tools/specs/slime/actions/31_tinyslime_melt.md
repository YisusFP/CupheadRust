# Accion 31: `SlimeLevelTinySlime.Melt`

- **Archivo C#:** `SlimeLevelTinySlime.cs` (linea 77, base `AbstractCollidableObject`)
- **Metodos incluidos:** `Melt`, `melt_cr`
- **AudioManager:** `level_blobrunner`, `level_blobrunner_reform`, `level_frogs_tall_firefly_death`
- **Parametros/Clips referenciados en C#:** `Continue`, `Melt`, `Unmelt`, `level_blobrunner_reform`, `level_frogs_tall_firefly_death`

## Codigo C# exacto
```csharp
	private void Melt()
	{
		melted = true;
		StartCoroutine(melt_cr());
	}

	private IEnumerator melt_cr()
	{
		GetComponent<Collider2D>().enabled = false;
		AudioManager.Stop("level_blobrunner");
		AudioManager.Play("level_frogs_tall_firefly_death");
		base.animator.Play("Melt");
		yield return base.animator.WaitForAnimationToEnd(this, "Melt");
		yield return CupheadTime.WaitForSeconds(this, properties.tinyMeltDelay);
		base.animator.SetTrigger("Continue");
		AudioManager.Play("level_blobrunner_reform");
		emitAudioFromObject.Add("level_blobrunner_reform");
		yield return CupheadTime.WaitForSeconds(this, properties.tinyTimeUntilUnmelt);
		base.animator.SetTrigger("Continue");
		yield return base.animator.WaitForAnimationToEnd(this, "Unmelt");
		melted = false;
		Health = properties.tinyHealth;
		GetComponent<Collider2D>().enabled = true;
	}
```
