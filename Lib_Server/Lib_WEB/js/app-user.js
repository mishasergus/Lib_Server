let email = localStorage.getItem("currentMail");
let first_time_book_apear = true;
let first_time_user_apear = true;
let first_time_user_top_apear = true;
let first_time_book_top_apear = true;
function makeGraduatedBookEl (name, nOfRents, totalRents, index){
  const div = document.createElement('div');
  if(first_time_book_top_apear){
    div.className = 'graduated flex';
  }
  else{
    div.className = 'graduated flex visible';
  }
  div.id = `graduated-book-${index}`;

  let percentValue = totalRents > 0 ? ((nOfRents / totalRents) * 100).toFixed(0) : 0;
  div.innerHTML = `
    <p class="score" id="score-book-${index}"><span>${nOfRents} rents</span></p>
    <p id="name-book-${index}">${name}</p>
    <div class="progress flex">
        <div class="full-progress">
            <div class="progress-bar" id="progress-bar-book-${index}" style="width: ${percentValue}%"></div>
        </div>
        <p class="percents" id="percents-book-${index}">${percentValue}%</p>
    </div>
  `;
  
  return div;
} 
function makeGraduatedUserEl (name, nOfRents, totalRents, index){
  const div = document.createElement('div');
  if(first_time_user_top_apear){
    div.className = 'graduated flex';
  }
  else{
    div.className = 'graduated flex visible';
  }
  div.id = `graduated-user-${index}`;

  let percentValue = totalRents > 0 ? ((nOfRents / totalRents) * 100).toFixed(0) : 0;
  div.innerHTML = `
    <p class="score" id="score-user-${index}"><span>${nOfRents} books</span></p>
    <p id="name-user-${index}">${name}</p>
    <div class="progress flex">
        <div class="full-progress">
            <div class="progress-bar" id="progress-bar-user-${index}" style="width: ${percentValue}%"></div>
        </div>
        <p class="percents" id="percents-user-${index}">${percentValue}%</p>
    </div>
  `;
  
  return div;
} 


function makeBookEl (name, author, quantity, index){
  const div = document.createElement('div');
  if (first_time_book_apear){
    div.className = 'book-el flex';
  }
  else{
    div.className = 'book-el flex visible';
  }

  div.id = `book-el-${index}`;

  const isDark = localStorage.getItem('theme') === "1";
  const crystalLeftSrc = isDark ? "./images/Group 37_dark.png" : "./images/Group 37.png";
  const crystalRightSrc = isDark ? "./images/Vector 13_dark.png" : "./images/Vector 13.png";

  div.innerHTML = `
    <img src="${crystalLeftSrc}" id="book-crystal-left" alt="crystal">
    <img src="${crystalRightSrc}" id="book-crystal-right" alt="crystal">
    <p id="name-book-${index}">${name}</p>
    <p id="author-book-${index}">${author}</p>
    <img src="./images/book_img_1.png" class="book-img" alt="book">
    <p id="number-book-${index}">${quantity}</p>
  `;
  div.addEventListener("click", function() {
    localStorage.setItem('currentBookName', name);
    localStorage.setItem('currentBookAuthor', author);
    localStorage.setItem('currentBookQuantity', quantity);
    localStorage.setItem('currentMail', email)
    window.location.href = "./book-order.html";
  })
  


  return div;
} 
function updateLeaderboard() {
  let params = "";
  fetch("http://127.0.0.1:9090/getTopBooks",{
    method:"POST",
    headers: {
        "Content-Type": "application/x-www-form-urlencoded"
    },
    body : params
  }).then(resp => resp.text()).then(text => {
    let topbookMenu = document.querySelector("#stat-collumn-book");
    topbookMenu.innerHTML = ""; 

    let topBookArr = text.split("~");

    for (let i = 1; i < topBookArr.length; i++) {

      let params = topBookArr[i].split("|");
      console.log(params);

      const newBookCard = makeGraduatedBookEl(params[0], params[1], params[2], i);

      topbookMenu.appendChild(newBookCard);
    }
    first_time_book_top_apear = false;
  })
  params = "";
  fetch("http://127.0.0.1:9090/getTopUsers",{
    method:"POST",
    headers: {
        "Content-Type": "application/x-www-form-urlencoded"
    },
    body : params
  }).then(resp => resp.text()).then(text => {
    let topuserMenu = document.querySelector("#stat-collumn-user");
    topuserMenu.innerHTML = ""; 

    let topuserArr = text.split("~");

    for (let i = 1; i < topuserArr.length; i++) {

      let params = topuserArr[i].split("|");
      console.log(params);

      const newBookCard = makeGraduatedUserEl(params[0], params[1], params[2], i);

      topuserMenu.appendChild(newBookCard);
    }
    first_time_user_top_apear = false;
  })

}

updateLeaderboard();
let bookArr;
let bookMenu = document.querySelector(".book-menu");
let bookInput = document.querySelector("#book-search");
let bookInputText = bookInput.value;
let sortButtonBook = document.querySelector(".sort-option.book.selected")
let sortType = sortButtonBook.textContent.toUpperCase();
console.log(sortType);
let params = "search=" + encodeURIComponent(bookInputText) + "&sortBy=" + encodeURIComponent(sortType);
fetch("http://127.0.0.1:9090/getBooks",{
  method:"POST",
  headers: {
      "Content-Type": "application/x-www-form-urlencoded"
  },
  body : params
}).then(resp => resp.text()).then(text => {
  bookMenu.innerHTML = ""; 

  bookArr = text.split("~");

  for (let i = 1; i < bookArr.length; i++) {

    let params = bookArr[i].split("|");
    console.log(params);

    const newBookCard = makeBookEl(params[0], params[1], params[2], i);

    bookMenu.appendChild(newBookCard);
  }
  first_time_book_apear = false;
})
///////////////////////////////////
document.querySelector("#book-swipe-left").addEventListener("click", function() {
  const cards = bookMenu.querySelectorAll(".book-el");
  if (cards.length > 4) {
    const lastCard = cards[cards.length - 1];
    lastCard.style.transitionDelay = '0s';
    lastCard.classList.add("slide-out-right");
    bookMenu.prepend(lastCard);
    setTimeout(() => {
      lastCard.classList.remove("slide-out-right");
    }, 5);
  }
});
document.querySelector("#book-swipe-right").addEventListener("click", function() {
  const cards = bookMenu.querySelectorAll(".book-el");
  
  const firstCard = cards[0];
  firstCard.style.transitionDelay = '0s';


  firstCard.classList.add("slide-out-left");

  setTimeout(() => {
    firstCard.classList.remove("slide-out-left"); 


    bookMenu.appendChild(firstCard); 
  }, 300);
  
});


///////////////////////////////////
document.querySelectorAll(".sort-option.book").forEach(el => el.addEventListener("click", function() {
  document.querySelector(".sort-option.book.selected").classList.remove("selected");
  el.classList.add("selected");
  let currentSearch = bookInput.value;
  let params = "search=" + encodeURIComponent(currentSearch) + "&sortBy=" + encodeURIComponent(el.textContent.toUpperCase());
  fetch("http://127.0.0.1:9090/getBooks",{
    method:"POST",
    headers: {
        "Content-Type": "application/x-www-form-urlencoded"
    },
    body : params
  }).then(resp => resp.text()).then(text => {
    bookMenu.innerHTML = ""; 
    console.log(1);

    bookArr = text.split("~");

    for (let i = 1; i < bookArr.length; i++) {

      let params = bookArr[i].split("|");
      console.log(params);

      const newBookCard = makeBookEl(params[0], params[1], params[2], i);

      bookMenu.appendChild(newBookCard);
    }
  })
}));
bookInput.addEventListener("input", function() {
  let currentSearch = bookInput.value;
  sortButtonBook = document.querySelector(".sort-option.book.selected")
  sortType = sortButtonBook.textContent.toUpperCase();
  let params = "search=" + encodeURIComponent(currentSearch) + "&sortBy=" + encodeURIComponent(sortType);
  fetch("http://127.0.0.1:9090/getBooks",{
    method:"POST",
    headers: {
        "Content-Type": "application/x-www-form-urlencoded"
    },
    body : params
  }).then(resp => resp.text()).then(text => {
    bookMenu.innerHTML = ""; 
    console.log(1);

    bookArr = text.split("~");

    for (let i = 1; i < bookArr.length; i++) {

      let params = bookArr[i].split("|");
      console.log(params);

      const newBookCard = makeBookEl(params[0], params[1], params[2], i);

      bookMenu.appendChild(newBookCard);
    }
  })
});

document.querySelector(".btn-logout").addEventListener('click', (e) => {
  window.location.href = "../start-menu.html";
})

let savedTheme = localStorage.getItem('theme');

if (savedTheme === "1") {
  console.log(savedTheme);
    toggleTheme();
} else {
  document.body.classList.remove('dark');
}



const themeBtn = document.querySelector('.btn-theme');

themeBtn.addEventListener('click', (e) => {
  const x = e.clientX;
  const y = e.clientY;
  
  document.documentElement.style.setProperty('--click-x', `${x}px`);
  document.documentElement.style.setProperty('--click-y', `${y}px`);


  document.startViewTransition(() => {
    toggleTheme();
  });
});

function toggleTheme() {
  const currentTheme = document.documentElement.getAttribute('data-theme');
  if (currentTheme === 'dark') {
    localStorage.setItem('theme', 0);
    document.documentElement.removeAttribute('data-theme');
    document.querySelector("#section-1-crystal-bottom").src = "./images/Group 35.png";
    document.querySelector("#section-1-crystal-top").src = "./images/Group 36.png";
    document.querySelectorAll("#book-crystal-left").forEach(el => {
      el.src = "./images/Group 37.png";
    })
    document.querySelectorAll("#book-crystal-right").forEach(el => {
      el.src = "./images/Vector 13.png";
    })

  } else {
    localStorage.setItem('theme', 1);
    document.documentElement.setAttribute('data-theme', 'dark');
    document.querySelector("#section-1-crystal-bottom").src = "./images/Group 35_dark.png";
    document.querySelector("#section-1-crystal-top").src = "./images/Group 36_dark.png";
    document.querySelectorAll("#book-crystal-left").forEach(el => {
      el.src = "./images/Group 37_dark.png";
    })
    document.querySelectorAll("#book-crystal-right").forEach(el => {
      el.src = "./images/Vector 13_dark.png";
    })
  }
}


let scrolled = 0;
let header = document.querySelector(".header-wrap");


window.addEventListener('scroll', () => {
  let currentScroll = window.pageYOffset || document.documentElement.scrollTop;

  if (currentScroll > scrolled && currentScroll > 100) {
    header.classList.add('header--hidden');
  } 
  else {
    header.classList.remove('header--hidden');
  }
  scrolled = currentScroll;
  document.querySelectorAll('.header-option.selected').forEach(el => {
    el.classList.remove('selected');
  });
  if(scrolled < 400){
  }
  else if(scrolled < 1200){
    document.querySelector('#header-option-sect-2').classList.add('selected');
  }
  else if(scrolled < 2012){
    document.querySelector('#header-option-sect-3').classList.add('selected');
  }
  else{
    document.querySelector('#header-option-sect-4').classList.add('selected');
  }
});





window.addEventListener("focus", function() {
    updateLeaderboard();
});


if ('IntersectionObserver' in window) {
    const observerOptions = {
        threshold: 0.15,
        rootMargin: '0px 0px -50px 0px'
    };

    const observer = new IntersectionObserver(function(entries) {
        entries.forEach(entry => {
            if (entry.isIntersecting) {
                entry.target.classList.add('visible');
                observer.unobserve(entry.target);
            }
        });
    }, observerOptions);

    setTimeout(function() {
        document.querySelectorAll('.sectoin-title, .sect1-paragraph, .add-btn').forEach(function(el) {
            observer.observe(el);
        });

        document.querySelectorAll('.search, .sort-option, .rental-input-sect, .input-sectoin').forEach(function(el, index) {
            el.style.transitionDelay = (index * 0.05) + 's';
            observer.observe(el);
        });
        document.querySelectorAll('.book-el').forEach(function(el, index) {
            el.style.transitionDelay = (index * 0.05) + 's';
            observer.observe(el);
        });
        document.querySelectorAll('.user-el').forEach(function(el, index) {
            el.style.transitionDelay = (index * 0.01) + 's';
            observer.observe(el);
        });
        document.querySelectorAll('.swipe, .sect-5-pretitle, #rental-btn, .status-terminal').forEach(function(el, index) {
            el.style.transitionDelay = (index * 0.05) + 's';
            observer.observe(el);
        });
        document.querySelectorAll('.graduated').forEach(function(el, index) {
            el.style.transitionDelay = (index * 0.05) + 's';
            observer.observe(el);
        });
    }, 100);
} else {
    document.querySelectorAll('.section-title, .sort-option').forEach(function(el) {
        el.classList.add('visible');
    });
}


window.addEventListener('mousemove', (e) => {
    document.querySelectorAll('.add-btn').forEach(button => {
        const rect = button.getBoundingClientRect();

        const x = e.clientX - rect.left;
        const y = e.clientY - rect.top;

        button.style.setProperty('--mouse-x', `${x}px`);
        button.style.setProperty('--mouse-y', `${y}px`);
    });
});

let section_5_wrap = document.querySelector("#section-5-wrap");
let section_5_width = section_5_wrap.offsetWidth;
let section_5_height = section_5_wrap.offsetHeight;
let possible_x = [];
let possible_y = [];
for(let i = 1; i < 8; i++){
  if(i!==3){
    let vert_line = document.createElement('div');
    vert_line.className = "vert_line";
    vert_line.style.left = `${section_5_width/8*i}px`
    possible_x.push(section_5_width/8*i);
    section_5_wrap.appendChild(vert_line);
  }

}
for(let i = 1; i < 8; i++){
  if(i!==1 && i!==5 && i!==7){
    let hor_line = document.createElement('div');
    hor_line.className = "hor_line";
    hor_line.style.top = `${section_5_height/8*i}px`;
    possible_y.push(section_5_height/8*i);
    section_5_wrap.appendChild(hor_line);
  }

}
console.log(possible_y);
function createLedExplosion(led, fragmentCount) {
    let centerX = led.offsetLeft + 10; 
    let centerY = led.offsetTop + 10; 

    led.style.display = 'none'; 
    led.classList.remove('visible');
    led.classList.add('invisible');

    for (let i = 0; i < fragmentCount; i++) {
        let fragment = document.createElement('div');
        fragment.className = 'led-fragment';

        let size = Math.floor(Math.random() * 4) + 5;
        fragment.style.width = `${size}px`;
        fragment.style.height = `${size}px`;

        fragment.style.left = `${centerX - size / 2}px`;
        fragment.style.top = `${centerY - size / 2}px`;

        let targetX = (Math.random() - 0.5) * 160;
        let targetY = (Math.random() - 0.5) * 160;

        fragment.style.setProperty('--tx', `${targetX}px`);
        fragment.style.setProperty('--ty', `${targetY}px`);

        let duration = Math.random() * 0.5 + 0.7;
        fragment.style.animationDuration = `${duration}s`;

        section_5_wrap.appendChild(fragment);

        setTimeout(() => {
          led.style.display = 'block'; 
            fragment.remove();
        }, duration * 1000);
    }
}
let leds_array = [];
for (let x of possible_x){
  for (let y of possible_y){
    let led = document.createElement('div');
    led.className = "led invisible";

    led.addEventListener('click', () => {
        if (led.classList.contains('visible')) {
          createLedExplosion(led, 7);
        }
    });

    led.style.top = `${y - 8.5}px`
    led.style.left = `${x - 8.5}px`

    section_5_wrap.appendChild(led);
    leds_array.push(led);
  }
}

function startFixedLedMatrix(leds, maxActiveLeds) {

    function runLedStream() {
        let inactiveLeds   = leds.filter(led => !led.classList.contains('visible'));
        
        if (inactiveLeds.length === 0) {
            return;
        }

        const randomLed = inactiveLeds[Math.floor(Math.random() * inactiveLeds.length)];

        const lifeTime = Math.floor(Math.random() * 3000) + 2000;

        const fadeSpeed = lifeTime / 3;
        randomLed.style.transitionDuration = `${fadeSpeed}ms`;

        randomLed.classList.remove('invisible');
        randomLed.classList.add('visible');

        setTimeout(() => {
            randomLed.classList.remove('visible');
            randomLed.classList.add('invisible');

            setTimeout(runLedStream, 200); 
            
        }, lifeTime);
    }

    for (let i = 0; i < maxActiveLeds; i++) {
        setTimeout(runLedStream, i * 400);
    }
}

startFixedLedMatrix(leds_array, 6);



