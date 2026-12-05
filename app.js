const circuits = [{"title": "Piezo Sensor + Keypad + LCD", "desc": "قياس الاهتزاز وتحديد حد القراءة من الكيباد", "file": "codes/01-piezo-keypad-lcd.ino"}, {"title": "Ultrasonic + LED + Buzzer", "desc": "قياس المسافة وتشغيل الإنذار", "file": "codes/02-ultrasonic-buzzer.ino"}, {"title": "Gas Sensor + LED + Buzzer", "desc": "قراءة الغاز وتشغيل الإنذار", "file": "codes/03-gas-buzzer.ino"}, {"title": "Gas Sensor + LED + Relay / DC Motor", "desc": "تشغيل الريلاي عند تجاوز حد الغاز", "file": "codes/04-gas-relay-motor.ino"}, {"title": "Ultrasonic + LED + Relay / DC Motor", "desc": "تشغيل الريلاي عند اقتراب جسم", "file": "codes/05-ultrasonic-relay-motor.ino"}, {"title": "Temperature Sensor (LM35)", "desc": "قياس الحرارة وتشغيل LED والبازر عند تجاوز الحد", "file": "codes/06-temperature-lm35.ino"}, {"title": "Sound Sensor (Microphone + LM358)", "desc": "قياس مستوى الصوت وتشغيل LED والبازر", "file": "codes/07-microphone-lm358.ino"}];

const cards=document.getElementById('cards');
circuits.forEach((c,i)=>{
 const article=document.createElement('article');article.className='card';
 article.innerHTML=`<h3>${i+1}. ${c.title}</h3><p>${c.desc}</p><button type="button">View submitted code</button><div class="codepanel"><p><strong>Submitted Arduino code</strong></p><button class="copy" type="button">Copy code</button><pre>Loading code…</pre></div>`;
 const panel=article.querySelector('.codepanel'),pre=article.querySelector('pre');
 article.querySelector('button').addEventListener('click',async()=>{
   panel.classList.toggle('open');
   if(!pre.dataset.loaded){try{const r=await fetch(c.file);pre.textContent=await r.text();pre.dataset.loaded='1'}catch(e){pre.textContent='Could not load code. Open the file in the codes folder.'}}
 });
 article.querySelector('.copy').addEventListener('click',async()=>{
   try{await navigator.clipboard.writeText(pre.textContent);article.querySelector('.copy').textContent='Copied'}
   catch(e){article.querySelector('.copy').textContent='Select and copy the code'}
 });
 cards.appendChild(article);
});
const gallery=document.getElementById('gallery');
for(let i=1;i<=6;i++){const fig=document.createElement('figure');fig.innerHTML=`<img src="images/reference-${i}.jpg" alt="Original laboratory reference image ${i}"><figcaption>Original supplied reference image ${i}</figcaption>`;gallery.appendChild(fig)}
