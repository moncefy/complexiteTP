import matplotlib.pyplot as plt

sizes = []
tri_bulle = []
tri_bulle_opt = []
tri_tas = []
tri_rapide = []
tri_distribution = []
tri_gnome = []

with open("resultats_RECU.txt") as f:
    lines = [line.strip() for line in f if line.strip()]

i = 0
while i < len(lines):
    if lines[i].startswith("Tableau de taille"):
        sizes.append(int(lines[i].split()[-1]))
        tri_bulle.append(float(lines[i+1].split()[2]))
        tri_bulle_opt.append(float(lines[i+2].split()[3]))
        tri_tas.append(float(lines[i+3].split()[3]))
        tri_rapide.append(float(lines[i+4].split()[2]))
        tri_distribution.append(float(lines[i+5].split()[3]))
        tri_gnome.append(float(lines[i+6].split()[2]))
        i += 7
    else:
        i += 1

plt.plot(sizes, tri_bulle, marker='o', label="Tri Bulle Récursif")
plt.plot(sizes, tri_bulle_opt, marker='o', label="Tri Bulle Opt Récursif")
plt.plot(sizes, tri_tas, marker='o', label="Tri par Tas Récursif")
plt.plot(sizes, tri_rapide, marker='o', label="Tri Rapide Récursif")
plt.plot(sizes, tri_distribution, marker='o', label="Tri par Distribution Récursif")
plt.plot(sizes, tri_gnome, marker='o', label="Tri Gnome Récursif")

plt.xlabel("Taille du tableau")
plt.ylabel("Temps (s)")
plt.title("Temps d'exécution des algorithmes de tri récursifs")
plt.legend()
plt.grid(True)

# Ajouter une annotation pour mentionner le problème de dépassement de capacité
plt.annotate('Problème de dépassement de capacité\nen récursivité pour > 200 éléments',
             xy=(0.5, 0.5), xycoords='axes fraction',
             xytext=(0.05, 0.05), textcoords='axes fraction',
             bbox=dict(boxstyle="round,pad=0.3", facecolor="yellow", alpha=0.7),
             fontsize=10, ha='left')

plt.savefig("algorithmes_des_tris_recursifs.png")

