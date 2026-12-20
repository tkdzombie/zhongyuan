'use strict';
const $=id=>document.getElementById(id);
const D=JSON.parse($('bundle').textContent);
$('bundle').remove();
const el=(tag,name,inside)=>{const p=document.createElement(tag);if(name)p.className=name;if(inside)p.textContent=inside;return p};
const pic=url=>{const p=el('img');p.alt='';p.src=url;p.draggable=false;return p};
const z=n=>String(n).padStart(2,'0');
const clk=s=>z(Math.floor(s/60))+':'+z(Math.floor(s)%60);
const tc=n=>clk(n/24)+':'+z(n%24);
const move=(i,N=12)=>(i+N)%N;
const reduced=matchMedia('(prefers-reduced-motion: reduce)');
const narrow=matchMedia('(max-width:740px)');
const tune=$('audio'), room=$('room'), film=document.querySelector('video');
const jump=$('toc'),quality=$('quality');
const h265=!!film.canPlayType('video/mp4; codecs="hvc1.2.4.L153.B0"');
let edition=h265?0:1, previewCut=h265?2:11, showing=-1, member=0, which=0, layer=0, listenTo=-1;
let token=0;
$('cover').src=D.hero;$('foil').src=D.title;
function halt(){
    token++;film.pause();film.removeAttribute('src');film.load();
    showing=-1;
}
room.addEventListener('close',halt);
$('leave').onclick=()=>room.close();
function openFilm(k,seconds=0,playing=true){
    const request=++token;
    tune.pause(); film.pause();
    const isMain=k<=1||k===14,isTrailer=k===2||k===11; showing=k;
    if(!room.open)room.showModal();
    const repeat=k===12;
    film.loop=repeat;
    $('filmName').textContent=isMain?'一灯归':isTrailer?'一分钟预告':k===3?'三维镜头分解':repeat?'两界同天　·　循环放映':'七月半，回家吃饭';
    $('error').hidden=true;$('external').href=D.files[k];
    jump.hidden=!isMain;
    quality.hidden=!(isMain||isTrailer);
    quality.options[1].text=isTrailer?'分享版':'高清';
    if(quality.options.length>2)quality.remove(2);
    if(isMain&&D.files[14])quality.add(new Option('4K 耳机版','14'));
    if(isTrailer){
        quality.value=k===2?'0':'1';
        previewCut=k;
    }
    if(isMain){
        edition=k;quality.value=String(k);
        jump.value=String(Math.min(11,Math.floor(seconds/40)));
    }
    film.poster=k===3?D.passes[0].view[0]:(k===4||k===5)?$('tallArt').src:repeat?$('landArt').src:D.hero;
    film.onerror=()=>{
        if(request!==token||!room.open)return;
        if(k===0){openFilm(1,seconds,playing);return}
        if(k===2){openFilm(11,seconds,playing);return}
        $('error').hidden=false;
    };
    // When switching prints on a paused frame the browser receives no play()
    // request. Let it load the replacement frame, including its seek target.
    film.preload=playing?'metadata':'auto';
    film.src=D.files[k];
    if(seconds>0)film.currentTime=seconds;
    if(playing)film.play().catch(e=>{
        if(request===token&&e.name!=='AbortError'&&e.name!=='NotAllowedError'&&k!==0)$('error').hidden=false;
    });
}
$('feature').onclick=()=>openFilm(edition);
$('trailer').onclick=()=>openFilm(previewCut);
$('making').onclick=()=>openFilm(3);
quality.onchange=()=>openFilm((showing<=1||showing===14)?Number(quality.value):quality.value==='0'?2:11,film.currentTime,!film.paused);
jump.onchange=()=>{film.currentTime=Number(jump.value)*40};
film.ontimeupdate=()=>{if(showing===0||showing===1||showing===14)jump.value=String(Math.min(11,Math.floor(film.currentTime/40)))};
document.addEventListener('keydown',e=>{
    if(!room.open || e.target.closest('button,select,input,video'))return;
    if(e.code==='Space'){
        e.preventDefault();
        if(film.paused)film.play().catch(()=>{});else film.pause();
    }
});
const folds=$('folds');
const numerals='一 二 三 四 五 六 七 八 九 十 十一 十二'.split(' ');
const tabs=D.chapters.map((q,i)=>{
    jump.add(new Option(clk(q.start)+'　'+q.title,i));
    const button=el('button','panel');
    button.append(pic(q.thumb),el('span','tab',q.title));
    const triangle=el('span','ret');triangle.innerHTML='<svg><use href="#play"/></svg>';button.append(triangle);
    button.onclick=()=>{if(member===i)openFilm(edition,q.start);else chapter(i)};
    button.onkeydown=e=>{
        if(e.key==='ArrowLeft'||e.key==='ArrowRight'){
            e.preventDefault();chapter(member+(e.key==='ArrowLeft'?-1:1));tabs[member].focus({preventScroll:true});
        }
    };
    folds.append(button);
    return button;
});
function chapter(i,scroll=true){
    member=move(i);
    const c=D.chapters[member];
    $('number').textContent='第'+numerals[member]+'章';$('part').textContent=c.title;$('start').textContent=clk(c.start);
    $('summary').textContent=c.info;
    tabs.forEach((t,j)=>{
        t.setAttribute('aria-pressed',String(member===j));
        t.setAttribute('aria-label',(member===j?'播放':'选择')+'第'+numerals[j]+'章 '+D.chapters[j].title);
    });
    if(scroll&&narrow.matches){
        const node=tabs[member];
        folds.scrollTo({left:node.offsetLeft-tabs[0].offsetLeft-(folds.clientWidth-node.clientWidth)/2,behavior:reduced.matches?'instant':'smooth'});
    }
    $('count').textContent='本章 '+c.cuts.length+' 个镜头　'+c.bpm+' BPM';
    $('cuts').replaceChildren(...c.cuts.map(q=>{
        const b=el('button');
        b.append(el('span','',q.shot),el('b','',q.name),el('span','',clk(q.start/24)));
        b.onclick=()=>openFilm(edition,q.start/24);
        b.title='从 '+tc(q.start)+' 开始播放';return b;
    }));
}
let settle;
folds.onscroll=()=>{
    if(!narrow.matches)return;
    clearTimeout(settle);
    settle=setTimeout(()=>{
        const r=folds.getBoundingClientRect(),center=r.x+r.width/2;
        const j=tabs.findIndex(t=>{let b=t.getBoundingClientRect();return b.left<=center&&b.right>=center});
        if(j>=0&&j!==member)chapter(j,false);
    },150);
};
$('earlier').onclick=()=>chapter(member-1);
$('later').onclick=()=>chapter(member+1);
$('from').onclick=()=>openFilm(edition,D.chapters[member].start);
chapter(0,false);
narrow.addEventListener('change',()=>{if(narrow.matches)chapter(member);else folds.scrollLeft=0});
const refs=D.passes.map((q,i)=>{
    const b=el('button');b.title=q.label;b.setAttribute('aria-label',q.label+' '+q.code);
    b.append(pic(q.view[2]));b.onclick=()=>compare(i);$('reference').append(b);
    b.onkeydown=e=>{
        if(e.key==='ArrowLeft'||e.key==='ArrowRight'){
            e.preventDefault();compare(move(which+(e.key==='ArrowLeft'?-1:1)));refs[which].focus({preventScroll:true});
        }
    };
    return b;
});
function wipe(){
    let q=Number($('edge').value)/10;
    $('bench').style.setProperty('--ratio',q+'%');
    $('layerName').hidden=q<17;document.querySelector('.complete').hidden=q>83;
    $('edge').setAttribute('aria-valuetext',Math.round(q)+'% '+(layer?'素模':'线框'));
}
function compare(i){
    which=i;
    const q=D.passes[i];
    refs.forEach((r,j)=>r.setAttribute('aria-pressed',String(j===i)));
    $('what').textContent=q.label;$('shot').textContent=q.code;
    $('note').textContent=q.text;$('tc').textContent=tc(q.n);
    $('sync').setAttribute('aria-label','从 '+tc(q.n)+' 开始播放正片');
    $('color').src=q.view[2];$('model').src=q.view[layer];
    $('layerName').textContent=layer?'素模':'线框';
    $('wire').setAttribute('aria-pressed',String(layer===0));$('clay').setAttribute('aria-pressed',String(layer===1));wipe();
}
$('edge').oninput=wipe;
$('wire').onclick=()=>{layer=0;compare(which)};
$('clay').onclick=()=>{layer=1;compare(which)};
$('sync').onclick=()=>openFilm(edition,D.passes[which].n/24);
compare(0);
const tracks=['配乐','环境与动作','电影立体声','5.1 环绕声'];
const about=[
    '从一声碗沿轻响，到钟鼓和弦乐在江面相遇。这里可以单独听完整配乐。',
    '听窗外的雨、轮轨擦过桥面、火舌翻卷和纸翼掠过耳边。',
    '完整电影混音。用耳机听纸鹤从江的一岸飞向另一岸。',
    '六声道独立混音。环绕声可通过支持多声道的播放器与音响系统收听。'];
if(D.files[15]){
    tracks.push('耳机空间混音');
    about.push('戴上耳机。00:52 列车擦过右肩，05:29 鹤群从头顶掠过，06:33 灯龙绕过江桥。');
}
const soundTabs=tracks.map((text,i)=>{
    const b=el('button','',text);b.onclick=()=>selectTrack(i);$('versions').append(b);return b;
});
// Cues are stored at original audio sample positions. Co-located cues share a picture frame.
const cueLists=tracks.map((_,index)=>{
    const marks=[];
    for(const [fr,sample,shot,ch,name,role,word,bpm] of D.cues){
        if(index<2&&index!==role)continue;
        let last=marks[marks.length-1];
        if(!last||last.fr!==fr){
            last={fr,sec:sample/48000,shot,ch,name,bpm,labels:[]};
            marks.push(last);
        }
        if(!last.labels.includes(word))last.labels.push(word);
    }
    return marks;
});
let currentCue=null;
function updateCue(pos){
    const list=cueLists[listenTo];
    let k=0;
    while(k+1<list.length&&list[k+1].sec<=pos+.00003)k++;
    const mark=list[k];
    if(currentCue===mark)return;
    currentCue=mark;
    $('cueStamp').textContent=tc(mark.fr)+'　'+mark.shot+'　'+mark.bpm+' BPM';
    $('cueLabel').textContent=mark.labels.join(' · ');
    $('viewCue').title=mark.ch+' · '+mark.name+'　'+tc(mark.fr);
}
function findCue(delta){
    const list=cueLists[listenTo];
    const index=move(list.indexOf(currentCue)+delta,list.length);
    const mark=list[index];
    tune.currentTime=mark.sec;
    drawWave(mark.sec);
}
$('prevCue').onclick=()=>findCue(-1);
$('nextCue').onclick=()=>findCue(1);
$('viewCue').onclick=()=>openFilm(listenTo===4?14:edition,Math.max(0,(currentCue.fr-24)/24));
const seek=$('scrub'),canvas=$('graph'),ctx=canvas.getContext('2d');
function drawWave(pos){
    updateCue(pos);
    const wave=D.sound[listenTo];
    const bars=Math.max(45,Math.floor(canvas.clientWidth/3.5)),sx=canvas.width/bars,h=canvas.height;
    ctx.clearRect(0,0,canvas.width,h);
    for(let i=0;i<bars;i++){
        let peak=0;
        for(let j=Math.floor(i*wave.length/bars);j<Math.ceil((i+1)*wave.length/bars);j++)peak=Math.max(peak,wave[j]);
        const a=Math.min(1,.05+peak*.925);
        ctx.fillStyle=pos*bars>=480*i?'#f0bf7d':'#7995a2';
        ctx.fillRect(i*sx,h*.5*(1-a),sx*.59,h*a);
    }
    ctx.fillStyle='#ffe7b9';ctx.fillRect(Math.min(canvas.width-4,pos/480*canvas.width),0,4,h);
    $('at').textContent=clk(pos);seek.value=String(pos);
}
function toggleAudio(){
    const active=!tune.paused;
    $('state').setAttribute('href',active?'#pause':'#play');
    $('listen').setAttribute('aria-label',(active?'暂停':'播放')+tracks[listenTo]);
}
function sing(){
    tune.play().catch(e=>{if(e.name!=='AbortError')$('hearing').textContent='请保存这条 WAV，用本地播放器收听。'});
}
function selectTrack(i){
    if(i===listenTo)return;
    const resume=!tune.paused,pos=tune.currentTime||0;tune.pause();listenTo=i;
    const trackPath=D.files[i===4?15:7+i];
    $('wav').href=trackPath;tune.src=trackPath;
    if(pos>0)tune.currentTime=pos>=480?0:pos;
    $('hearing').textContent=about[i];
    soundTabs.forEach((b,j)=>b.setAttribute('aria-pressed',String(i===j)));
    drawWave(tune.currentTime);toggleAudio();if(resume)sing();
}
seek.oninput=()=>{tune.currentTime=Number(seek.value);drawWave(Number(seek.value))};
tune.ontimeupdate=()=>drawWave(tune.currentTime);
tune.onpause=tune.onplay=toggleAudio;
$('listen').onclick=()=>{if(tune.paused)sing();else tune.pause()};
window.addEventListener('resize',()=>drawWave(tune.currentTime));
selectTrack(0);
for(let [text,file] of [['预告分享版',11],['正片 4K',0],['耳机版 4K',14],['高清版',1],['ProRes 母版',6]]){
    if(!D.files[file])continue;
    const a=el('a','',text);
    a.href=D.files[file];a.title=D.files[file];
    $('prints').append(a);
}
const gallery=$('gallery'), strip=$('gStrip');
const wideIndex=D.photos.findIndex(row=>row.label==='两界同天');
if(D.files[4]&&D.files[12]&&wideIndex>=0){
    $('encore').hidden=false;
    $('landArt').src=D.photos[wideIndex].img;
    $('tallArt').src=D.photos.find(row=>row.label==='竖版海报').img;
    $('saveWide').href=D.files[13];$('saveTall').href=D.files[5];
    $('tallFilm').onclick=$('tallButton').onclick=()=>openFilm(4);
    $('landFilm').onclick=$('loopButton').onclick=()=>openFilm(12);
    $('keyprint').onclick=()=>{gallery.showModal();showPhoto(wideIndex)};
}else $('encore').remove();
$("gPhoto").src=D.photos[0].img;
const gTabs=D.photos.map((q,i)=>{
    const b=el('button');b.append(pic(q.img));
    b.title=q.label;b.setAttribute('aria-label',q.label);
    b.onclick=()=>showPhoto(i);
    strip.append(b);return b;
});
let photoIndex=0;
function showPhoto(index){
    photoIndex=move(index,gTabs.length);
    const q=D.photos[photoIndex],n=gTabs[photoIndex];
    $('gPhoto').src=q.img;$('gPhoto').alt=q.label;
    $('gCounter').textContent=z(photoIndex+1)+' / '+gTabs.length;
    $('gTitle').textContent=q.label;
    $('gOpen').hidden=!q.shot;
    $('gTime').textContent=q.shot?tc(q.frame):'';
    $('gSave').href=q.src;
    gTabs.forEach((b,j)=>b.setAttribute('aria-pressed',String(j===photoIndex)));
    const x=n.offsetLeft-strip.offsetLeft+(n.offsetWidth-strip.clientWidth)/2;
    strip.scrollTo({left:x,behavior:reduced.matches?'instant':'smooth'});
}
$('album').onclick=()=>{
    const first=D.photos.findIndex(p=>p.shot&&Math.floor(p.frame/960)===member);
    gallery.showModal();showPhoto(first<0?0:first);
};
$('gOpen').onclick=()=>{const n=D.photos[photoIndex].frame;gallery.close();openFilm(edition,n/24)};
$('gClose').onclick=()=>gallery.close();
$('gLeft').onclick=()=>showPhoto(photoIndex-1);
$('gRight').onclick=()=>showPhoto(photoIndex+1);
gallery.onkeydown=e=>{
    if(['ArrowRight','ArrowLeft','Home','End'].includes(e.key)){
        e.preventDefault();
        showPhoto(e.key==='Home'?0:e.key==='End'?-1:photoIndex+(e.key==='ArrowLeft'?-1:1));
    }
};
const frameEl=document.querySelector('.gFrame');
let swipe=null;
frameEl.onpointerdown=e=>{
    if(!e.isPrimary)return;
    swipe=[e.clientX,e.clientY];frameEl.setPointerCapture(e.pointerId);
};
frameEl.onpointerup=e=>{
    if(!swipe||!e.isPrimary)return;
    const x=e.clientX-swipe[0],y=e.clientY-swipe[1];
    if(Math.abs(x)>42&&Math.abs(x)>Math.abs(y)*1.27)showPhoto(photoIndex+(x<0?1:-1));
    swipe=null;
};
frameEl.onpointercancel=()=>{swipe=null};
