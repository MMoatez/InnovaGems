# InnovaGems

Application desktop de gestion de bijouterie, développée en C++ avec le framework **Qt** (Qt Widgets).
Projet réalisé par l'équipe **CodeNova** en 2ᵉ année préparatoire Ingénierie Math-Info (2024), dans le cadre d'un cahier des charges visant à moderniser la gestion d'une bijouterie classique en y intégrant des technologies IoT.

## Équipe CodeNova

- Moatez Mathlouthi
- Ahlem Ghenimi
- Cyrine Gaaloul
- Yassin Boudhraa
- Walid Fehri

## Contexte

Les bijouteries traditionnelles font face à des défis de gestion de l'inventaire, des ventes, des employés et de la relation client, avec des enjeux forts de confidentialité des données. InnovaGems propose une solution desktop tout-en-un qui centralise ces opérations et y ajoute des fonctionnalités avancées (codes QR, alertes de stock, maintenance prédictive via capteurs IoT).

## Fonctionnalités

### Gestion des clients
- Ajout, modification, suppression et affichage des clients (CIN, nom, prénom, adresse, e-mail, téléphone, date d'inscription)
- Recherche par CIN, statistiques clients
- Génération de code QR par client
- Export de la liste des clients en PDF / Excel

### Gestion des employés
- CRUD complet (ID, nom, prénom, adresse, e-mail, téléphone, date d'embauche, poste)
- Authentification (login, mot de passe, question secrète) et réinitialisation de mot de passe
- Tri par nom, recherche par ID
- Statistiques et export PDF

### Gestion de stock (atelier / entrepôt)
- CRUD des articles (nom, quantité, prix, date d'enregistrement, employé responsable)
- Tri par type, recherche par nom
- Statistiques de vente par article et par période
- Alerte visuelle et sonore en cas de stock faible
- Historique des entrées/sorties et modifications (traçabilité par employé)
- Export PDF de la fiche de stock

### Gestion de l'atelier
- CRUD des ateliers (équipements, état, disponibilité, coût d'acquisition)
- Réservation d'équipement
- Maintenance prédictive : capteurs IoT (température, pression, vibrations, niveaux de fluides) remontés via liaison série (Arduino) pour anticiper les pannes
- Statistiques de disponibilité et rapports PDF

### Gestion des fournisseurs
- CRUD fournisseurs, recherche par nom
- Génération d'étiquettes à code-barres
- Confirmation de commande par e-mail (SMTP)
- Statistiques des transactions et rapports PDF

## Technologies

- **C++11** / **Qt** (widgets, sql, charts, printsupport, network, multimedia, serialport, axcontainer)
- Base de données via **QODBC** (SQL)
- Génération de QR codes et codes-barres
- Envoi d'e-mails via **SMTP**
- Communication série avec **Arduino** pour les capteurs IoT

## Structure du projet

| Fichier | Rôle |
|---|---|
| `main.cpp` / `mainwindow.*` | Point d'entrée et fenêtre principale |
| `connection.*` | Connexion à la base de données (ODBC) |
| `client.*` | Module Gestion des clients |
| `employe.*` | Module Gestion des employés |
| `entrepot.*` | Module Gestion de stock |
| `atelier.*` | Module Gestion de l'atelier |
| `fournisseurs.*` | Module Gestion des fournisseurs |
| `arduino.*` | Communication avec les capteurs IoT (maintenance prédictive) |
| `qrcode.*` | Génération des codes QR |
| `smtp.*` | Envoi d'e-mails (confirmations, notifications) |
| `incendie.*` | Module d'alerte incendie |
| `password.*` / `verification.*` | Authentification et sécurité des comptes employés |

## Prérequis

- [Qt Creator](https://www.qt.io/product/development-tools) (Qt 5.x, testé avec Qt Creator 4.8)
- Compilateur compatible C++11
- Un pilote **ODBC** configuré vers la base de données `base_f`
- OpenSSL (pour la prise en charge SSL, voir `Atelier_Connexion.pro`)

## Installation et exécution

1. Cloner le dépôt :
   ```bash
   git clone https://github.com/MMoatez/InnovaGems.git
   ```
2. Ouvrir `Atelier_Connexion.pro` dans Qt Creator.
3. Configurer la source de données ODBC `base_f` (voir `connection.cpp`) et adapter les identifiants de connexion.
4. Compiler puis exécuter le projet (bouton *Run* de Qt Creator).

> ⚠️ Les identifiants de connexion à la base de données présents dans `connection.cpp` sont codés en dur à des fins de démonstration scolaire. Pensez à les retirer du code ou à les externaliser (variables d'environnement / fichier de configuration non versionné) avant tout usage réel, puisque le dépôt est public.

## Documents

Le cahier des charges complet et la présentation du projet (contexte, étude de l'existant, étude de la concurrence, expression des besoins, conception graphique) sont disponibles séparément.

## Licence

Projet académique réalisé dans le cadre d'un cursus d'ingénierie (2024). Aucune licence spécifique n'est attribuée à ce jour.
