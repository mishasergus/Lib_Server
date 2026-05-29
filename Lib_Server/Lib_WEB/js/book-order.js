let email = localStorage.getItem("currentMail");
let bookName = localStorage.getItem("currentBookName");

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

document.querySelector("#book-clean-btn-add").addEventListener("click", function() {
    window.location.href = "../user.html";
});

document.querySelector("#book-save-btn-add").addEventListener("click", function() {
    let quantityInput = document.querySelector("#book-quantity-input-add");
    let dateInput = document.querySelector("#book-date-input-add");
    let today = new Date();

    today.setHours(0, 0, 0, 0);
    let selectedDate = new Date(dateInput.value);
    if(dateInput.value === ""){
        dateInput.placeholder = "Enter date";
        return;
    }
    if(selectedDate <= today){
        dateInput.value = "";
        return;
    }
    if(quantityInput.value === "" || Number(quantityInput.value) < 0){
        quantityInput.value = "";
        quantityInput.placeholder = "Write possitive quantity";
        return;
    }
    let params = "email=" + encodeURIComponent(email) + "&name=" + encodeURIComponent(bookName) + "&quantity=" + encodeURIComponent(quantityInput.value) + "&due_date=" + encodeURIComponent(dateInput.value);
    fetch("http://127.0.0.1:9090/createOrder",{
        method:"POST",
        headers: {
            "Content-Type": "application/x-www-form-urlencoded"
        },
        body : params
        }).then(resp => resp.text()).then(text => {
            if(text === "1"){
                window.location.href = "../user.html";
            }
        })
    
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
        document.querySelectorAll('.search, .sectoin-title, .text-to-apear, .save-btn, .clean-btn').forEach(function(el, index) {
            el.style.transitionDelay = (index * 0.05) + 's';
            observer.observe(el);
        });
    }, 100);
} else {
    document.querySelectorAll('.search, .sectoin-title, .text-to-apear, .save-btn, .clean-btn').forEach(function(el) {
        el.classList.add('visible');
    });
}