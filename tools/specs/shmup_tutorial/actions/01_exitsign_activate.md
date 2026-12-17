# Accion 01: `ShmupTutorialExitSign.Activate`

- **Archivo C#:** `ShmupTutorialExitSign.cs` (linea 8, base `AbstractLevelInteractiveEntity`)
- **Metodos incluidos:** `Activate`

## Codigo C# exacto
```csharp
	protected override void Activate()
	{
		if (!activated)
		{
			base.Activate();
			StartCoroutine(go_cr());
		}
	}
```
