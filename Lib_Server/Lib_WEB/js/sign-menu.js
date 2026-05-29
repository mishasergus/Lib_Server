let savedTheme = localStorage.getItem('theme');
if (savedTheme === "1") {
    toggleTheme();
} else {
    document.body.classList.remove('dark');
}


function toggleTheme() {
  const currentTheme = document.documentElement.getAttribute('data-theme');
  if (currentTheme === 'dark') {
    localStorage.setItem('theme', 0);
    document.documentElement.removeAttribute('data-theme');

  } else {
    localStorage.setItem('theme', 1);
    document.documentElement.setAttribute('data-theme', 'dark');
  }
}

const canvas = document.getElementById('particles-canvas');
const ctx = canvas.getContext('2d');
let width, height, particles;
const colors = [
    () => getComputedStyle(document.documentElement).getPropertyValue('--light').trim(),
    () => getComputedStyle(document.documentElement).getPropertyValue('--main').trim(),
    () => getComputedStyle(document.documentElement).getPropertyValue('--dark').trim()
];

function initParticles() { 
    width = canvas.width = window.innerWidth;
    height = canvas.height = window.innerHeight; 
    particles = []; 
    const particleCount = Math.floor(width / 5); 
    for (let i = 0; i < particleCount; i++) { 
        particles.push(new Particle()); 
    } }
class Particle { 
    constructor() { 
        this.x = Math.random() * width; 
        this.y = Math.random() * height; 
        this.size = Math.random() * 4 + 0.5; 
        this.speedX = Math.random() * 0.4 - 0.2; 
        this.speedY = Math.random() * 1.5 + 0.5; 
        this.colorIndex = Math.floor(Math.random() * colors.length);
        this.opacity = Math.random() + 0.2;
    } 
    update() { 
        this.x += this.speedX; 
        this.y += this.speedY; 
        if (this.y > height) { 
            this.y = 0 - this.size; 
            this.x = Math.random() * width; 
        } 
        if (this.x > width) 
            this.x = 0; 
        if (this.x < 0) 
            this.x = width; 
    } 
    draw() { 
        ctx.fillStyle = colors[this.colorIndex]();
        ctx.beginPath(); 
        ctx.arc(this.x, this.y, this.size, 0, Math.PI * 2); 
        ctx.fill(); 
    } 
}
function animateParticles() { 
    ctx.clearRect(0, 0, width, height); 
    for (let p of particles) { 
        p.update(); 
        p.draw(); 
    } 
    requestAnimationFrame(animateParticles); 
}
window.addEventListener('resize', initParticles); initParticles(); animateParticles();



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
        document.querySelectorAll('#sign-btn, #login-btn, .seporator, .text-to-apear, .search-sign').forEach(function(el, index) {
            el.style.transitionDelay = (index * 0.05) + 's';
            observer.observe(el);
        });
    }, 100);
} else {
    document.querySelectorAll('#sign-btn, #login-btn, .seporator, .text-to-apear, .search-sign').forEach(function(el) {
        el.classList.add('visible');
    });
}

document.querySelector("#sign-btn").addEventListener("click", function() {
    let nameInput = document.querySelector("#user-name-input-sign");
    let nameInputText = nameInput.value;
    let emailInput = document.querySelector("#user-email-input-sign");
    let emailInputText = emailInput.value;
    let passwordInput = document.querySelector("#user-password-input-sign");
    let passwordInputText = passwordInput.value;
    let params = "email=" + encodeURIComponent(emailInputText);
    if(nameInputText === ""){
        nameInput.placeholder = "Enter name";
        return;
    }
    if(emailInputText === ""){
        emailInput.placeholder = "Enter email";
        return;
    }
    if(passwordInputText === ""){
        passwordInput.placeholder = "Enter password";
        return;
    }
    if(emailInputText === "admin"){
        emailInput.value = "";
        emailInput.placeholder = "Email occupied";
        return;
    }
    fetch("http://127.0.0.1:9090/isUserExists",{
        method:"POST",
        headers: {
            "Content-Type": "application/x-www-form-urlencoded"
        },
        body : params
    }).then(resp => resp.text()).then(text => {
        if(text === "0"){
            params = "email=" + encodeURIComponent(emailInputText) + "&password=" + encodeURIComponent(passwordInputText) + "&name=" + encodeURIComponent(nameInputText);
            fetch("http://127.0.0.1:9090/createUser",{
                method:"POST",
                headers: {
                    "Content-Type": "application/x-www-form-urlencoded"
                },
                body : params
            }).then(resp => resp.text()).then(text => {
                if(text === "1"){
                    localStorage.setItem("currentMail", emailInputText);
                    window.location.href = "../user.html";
                }
                else{
                }
            })

        }
        else{
            emailInput.value = "";
            emailInput.placeholder = "Email occupied";
            return;
        }
    })
})