# PGJ1205 — ChambouleTout

Projet maître du cours **PGJ1205 TD1** — Unreal Engine 5.5
Suivez ce guide dans l'ordre. Ne sautez pas d'étapes.

---

## 1. Premier lancement — à refaire à chaque fois que vous changez de machine ou téléchargez un projet

### Obtenir le projet

**Option A — via Git :**
```bash
git lfs install
git clone [URL_DU_REPO]
git lfs pull
```

**Option B — téléchargement ZIP :**  
Télécharger et extraire le ZIP. Vérifier que le chemin ne contient **ni espaces ni accents**  
(ex: `D:/Cours/PGJ1205/ChambouleTout`).

---

### Procédure de setup

**1 — Supprimer les dossiers de build** si présents :
```
Binaries/
Intermediate/
.vs/
*.sln
```

**2 — Générer les fichiers Visual Studio**  
Clic droit sur `ChambouleTout.uproject` → **Generate Visual Studio project files**

**3 — Ouvrir le .sln dans Visual Studio**  
Vérifier que la configuration affichée en haut est :
```
Development Editor  |  Win64
```

**4 — Builder**  
Menu **Build → Build Solution** — attendre la fin, surveiller l'onglet **Output**.  
✅ Succès : `Build : 1 succeeded, 0 failed`

**5 — Ouvrir l'éditeur**  
Double-clic sur `ChambouleTout.uproject` — seulement après un build réussi.

---

## 2. Workflow quotidien — même machine

| Situation | Quoi faire |
|---|---|
| Reprise normale, pas de code modifié | Ouvrir le `.uproject` directement |
| Du code C++ a été modifié | Fermer UE → **Build Solution** dans VS → Relancer UE |
| Petit changement dans un `.cpp` | Live Coding : `Ctrl + Alt + F11` depuis l'éditeur |
| Nouvelle classe / nouveau `UPROPERTY` | Build complet + redémarrer l'éditeur (Live Coding insuffisant) |
| Comportement bizarre / crash inexpliqué | Supprimer `Binaries/` + `Intermediate/` → Régénérer → Build complet |

**Règle assets — importante :**  
Ne jamais déplacer ou renommer un fichier depuis l'explorateur Windows.  
Toujours utiliser le **Content Browser** de l'éditeur UE.

---

## 3. Erreurs courantes

| Symptôme | Solution |
|---|---|
| `Missing Modules / could not be compiled` | Supprimer `Binaries/` + `Intermediate/` → Régénérer le `.sln` → Build Solution |
| `LNK2019` / `LNK2001` | Vérifier `ChambouleTout.Build.cs` — module manquant dans `PublicDependencyModuleNames` |
| `C2143 : missing ';' before '*'` | `#include` manquant dans le `.h` — vérifier que `.generated.h` est bien le dernier include |
| VS ne trouve plus le projet | Clic droit `.uproject` → Generate VS project files → Rouvrir le `.sln` |
| Shaders compilent en boucle | Supprimer `Saved/ShaderCache/` et relancer |
| `compiler is not a preferred version` | Ouvrir le **Visual Studio Installer** → installer la version MSVC recommandée par UE 5.5 |

> 💡 Le vrai message d'erreur est toujours dans l'onglet **Output** de VS — pas dans la popup d'UE, pas dans Error List.

