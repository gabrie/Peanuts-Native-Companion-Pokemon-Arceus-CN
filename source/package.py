import json, hashlib, pathlib, shutil, zipfile, subprocess, os
base = pathlib.Path('/opt/peanuts-work/arceus-game/companion')
src = base/'x103'; dst = base/'x104'
if dst.exists(): shutil.rmtree(dst)
shutil.copytree(src, dst)
# module
so = pathlib.Path('/opt/peanuts-work/arceus-game/src-cn/build-android/01001F5010DFA000.so')
# strip
subprocess.run(['llvm-strip','--strip-all','-o',str(dst/'dualscreen/modules/android-arm64-v8a/01001F5010DFA000.so'),str(so)],check=False)
if not (dst/'dualscreen/modules/android-arm64-v8a/01001F5010DFA000.so').exists():
    shutil.copy(so, dst/'dualscreen/modules/android-arm64-v8a/01001F5010DFA000.so')
sha = hashlib.sha256((dst/'dualscreen/modules/android-arm64-v8a/01001F5010DFA000.so').read_bytes()).hexdigest()
print('android sha', sha)
# linux module keep official? package.json pins both; keep linux as is (not used on Lite+)
for fn in ('package.json','dualscreen/manifest.json'):
    p = dst/fn; d = json.loads(p.read_text())
    d['version'] = '1.0.4'
    if 'name' in d: d['name'] = '宝可梦传说 阿尔宙斯下屏插件'
    # update module sha
    def walk(o):
        if isinstance(o,dict):
            if o.get('path','').endswith('android-arm64-v8a/01001F5010DFA000.so'):
                o['sha256'] = sha
            for v in o.values(): walk(v)
        elif isinstance(o,list):
            for v in o: walk(v)
    walk(d)
    if fn.endswith('manifest.json'):
        titles={'Map':'地图','Pokemon':'宝可梦','Pokedex':'图鉴','Satchel':'包包','Missions':'任务','Settings':'设置','Battle':'战斗','Version':'版本'}
        def walk2(o):
            if isinstance(o,dict):
                for k,v in list(o.items()):
                    if isinstance(v,str):
                        v=v.replace('Choose area manually','手动选择地区')
                        v=v.replace('Area: Auto / Village / areas 1 to 5','地区：自动／祝庆村／地区1～5')
                        v=v.replace('Party unavailable','队伍暂不可用')
                        v=v.replace('Satchel unavailable','包包暂不可用')
                        v=v.replace('No items','没有道具')
                        v=v.replace('Supported game version','支持的游戏版本')
                        v=v.replace('Update the game to 1.1.1','请将游戏更新至 1.1.1')
                        v=v.replace('The companion stays off on other versions.','其他版本下本插件不会启用。')
                        if v.endswith(':Unavailable') or v=='Unavailable':
                            v=v.replace('Unavailable','暂不可用')
                        if k=='title' and v in titles: v=titles[v]
                        o[k]=v
                    else: walk2(v)
            elif isinstance(o,list):
                for v in o: walk2(v)
        walk2(d)
        # compact manifest
        p.write_text(json.dumps(d,ensure_ascii=False,separators=(',',':')))
    else:
        p.write_text(json.dumps(d,ensure_ascii=False,indent=1))
    print(fn,'done')
# zip official filename
out = base/'01001F5010DFA000-PokemonLegendsArceus-1.0.4.dsmod.zip'
with zipfile.ZipFile(out,'w',zipfile.ZIP_DEFLATED) as z:
    for f in sorted(dst.rglob('*')):
        if f.is_file(): z.write(f, f.relative_to(dst))
print(out, out.stat().st_size, hashlib.sha256(out.read_bytes()).hexdigest())
with zipfile.ZipFile(out) as z: print(z.namelist())
