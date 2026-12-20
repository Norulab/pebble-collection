"""Generate one standalone SDK project per watchface and check each PBW."""
import hashlib, json, shutil, subprocess, sys, uuid, zipfile
from pathlib import Path
faces = ['Quai 08','Semaine','En marge','Balise','Plein jour','Magnetique','Siq','Palmette','Motel 59','Echappee','Eclisse','Impulsion','Banquise','Bauhaus','Ligne de fuite']
def build(i):
    name=faces[i-1]
    slug=name.lower().replace(" ","-")
    package=json.loads(Path("template.json").read_text())
    package["name"]="norulab-"+slug
    app=package["pebble"]
    app["displayName"]=name+" by Norulab"
    app["uuid"]=str(uuid.uuid5(uuid.NAMESPACE_URL,"https://github.com/Norulab/pebble-collection/"+slug))
    root=Path("projects")/slug
    (root/"src/c").mkdir(parents=True,exist_ok=True)
    (root/"package.json").write_text(json.dumps(package,indent=2))
    shutil.copy("wscript",root)
    shutil.copy("src/c/main.c",root/"src/c")
    (root/"src/c/edition.h").write_text(f"#define FACE {i}\n")
    with (root/"compile.log").open("w") as log:
        subprocess.run(["pebble","build"],cwd=root,stdout=log,stderr=subprocess.STDOUT,check=True)
    f=root/"build"/(slug+".pbw")
    with zipfile.ZipFile(f) as z:
        assert not z.testzip()
        assert json.loads(z.read("appinfo.json"))["uuid"]==app["uuid"]
        for target in app["targetPlatforms"]:
            assert len(z.read(target+"/pebble-app.bin"))>400
            assert json.loads(z.read(target+"/manifest.json"))["application"]["name"]=="pebble-app.bin"
    Path("dist").mkdir(exist_ok=True)
    shutil.copy(f,"dist")
    print(hashlib.sha256(f.read_bytes()).hexdigest(),f.name,flush=True)
if __name__=="__main__":
    for i in map(int,sys.argv[1:] or range(1,len(faces)+1)): build(i)
