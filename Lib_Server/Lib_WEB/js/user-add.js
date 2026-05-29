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

document.querySelector("#user-clean-btn-add").addEventListener("click", function() {
    window.location.href = "../index.html";
});

document.querySelector("#user-seve-btn-add").addEventListener("click", function() {
    let nameInput = document.querySelector("#user-name-input-add");
    let emailInput = document.querySelector("#user-email-input-add");
    let passwordInput = document.querySelector("#user-password-input-add");
    if(nameInput.value === ""){
        nameInput.placeholder = "Enter name";
        return;
    }
    if(emailInput.value === ""){
        emailInput.placeholder = "Enter email";
        return;
    }
    if(passwordInput.value === ""){
        emailInput.placeholder = "Enter email";
        return;
    }
    let params = "email=" + encodeURIComponent(emailInput.value);
    fetch("http://127.0.0.1:9090/isUserExists",{
        method:"POST",
        headers: {
            "Content-Type": "application/x-www-form-urlencoded"
        },
        body : params
        }).then(resp => resp.text()).then(text => {
            if(text === "0"){
                params = "name=" + encodeURIComponent(nameInput.value) + "&email=" + encodeURIComponent(emailInput.value) + "&password=" + encodeURIComponent(passwordInput.value);
                fetch("http://127.0.0.1:9090/createUser",{
                    method:"POST",
                    headers: {
                        "Content-Type": "application/x-www-form-urlencoded"
                    },
                    body : params
                }).then(resp => resp.text()).then(text => {
                    if(text === "1"){
                        window.location.href = "../index.html";
                    }
                })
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