<style>
#rsvp{margin:0 auto;max-width:380px}
#rsvp .choices{display:grid;gap:10px;margin:21px 0 0}
#rsvp label{display:flex;align-items:center;text-align:left;gap:14px;cursor:pointer;padding:12px 18px;font-size:20px;line-height:1.3;border:1px solid var(--line);border-radius:8px}
#rsvp label:has(:checked){background:#f2f7f4;border-color:var(--heart);color:var(--em)}
#rsvp input{width:18px;height:18px;accent-color:var(--heart);margin:0}
#rsvp button{cursor:pointer;background:var(--em);color:white;border-color:var(--em);width:100%;margin-top:16px;letter-spacing:.025em;font-size:18px;border-radius:8px}
#rsvp button:disabled{opacity:.55;cursor:default}
#rsvp button:focus-visible{outline:2px solid var(--gold);outline-offset:3px}
#rsvp .message{margin:14px auto 0;color:var(--em);font-size:18px}
#rsvp .message:empty{display:none}
#rsvp .message.error{color:#953332}
</style>
<form id="rsvp" aria-label="Підтвердження присутності" method="post" action="https://docs.google.com/forms/d/e/1FAIpQLSerBEcqVkC8plIZm-hWujEap05uxINgnrKSMOpmUBmJBuMvRw/formResponse">
  <p id="attend-question">Чи будете ви з нами 5 червня?</p>
  <div class="deadline">Просимо відповісти до 5 травня 2027 року</div>
  <input type="hidden" name="entry.1954186352" value="{{ page.guest_code }}">
  <div class="choices" role="radiogroup" aria-labelledby="attend-question">
    <label><input type="radio" name="entry.1824033828" value="З радістю буду" required> З радістю буду</label>
    <label><input type="radio" name="entry.1824033828" value="На жаль, не зможу" required> На жаль, не зможу</label>
  </div>
  <button class="btn" type="submit" disabled>Підтвердити відповідь</button>
  <p class="message" role="status" aria-live="polite"></p>
  <noscript>Увімкніть JavaScript або повідомте Поліну чи Максима особисто.</noscript>
</form>
<script>
(()=>{
  const form=document.getElementById('rsvp');
  const choices=[...form.querySelectorAll('input[type=radio]')];
  const button=form.querySelector('button'), message=form.querySelector('.message');
  const key='pm-wedding-v1:{{ page.guest_code }}';
  let last='',busy=false;
  try {last=localStorage.getItem(key)||''} catch {}
  if(!choices.some(input=>input.value===last)) last='';
  choices.forEach(input=>input.checked=input.value===last);
  function paint(){
    const selected=choices.find(input=>input.checked);
    choices.forEach(input=>input.disabled=busy);
    button.disabled=busy||!selected||selected.value===last;
    button.textContent=busy?'Надсилаємо…':last?'Оновити відповідь':'Підтвердити відповідь';
  }
  if(last)message.textContent='Остання відповідь із цього пристрою — «'+last+'».';
  form.addEventListener('change',()=>{message.textContent='';paint()});
  form.addEventListener('submit',async e=>{
    e.preventDefault();
    if(busy||button.disabled||!form.reportValidity())return;
    const body=new URLSearchParams(new FormData(form));
    const selected=choices.find(input=>input.checked).value;
    busy=true;paint();message.classList.remove('error');message.textContent='';
    const controller=new AbortController(),timer=setTimeout(()=>controller.abort(),15000);
    try{
      if(!navigator.onLine)throw new Error('offline');
      const result=await fetch(form.action,{method:'POST',mode:'no-cors',credentials:'omit',referrerPolicy:'no-referrer',body,signal:controller.signal});
      if(result.type!=='opaque'&&!result.ok)throw new Error('delivery');
      last=selected;
      try{localStorage.setItem(key,last)}catch{}
      message.textContent=last===choices[0].value?'Відповідь надіслано. Дякуємо й до зустрічі!':'Відповідь надіслано. Дякуємо, що повідомили!';
    }catch{
      message.classList.add('error');
      message.textContent='Не вдалося перевірити надсилання. Спробуйте ще раз або напишіть Поліні чи Максиму.';
    }finally{clearTimeout(timer);busy=false;paint()}
  });
  paint();
})();
</script>
