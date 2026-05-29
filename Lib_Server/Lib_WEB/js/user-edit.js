let savedTheme = localStorage.getItem('theme');
let oldName = localStorage.getItem('currentUserName');
let oldEmail = localStorage.getItem('currentUserEmail');
let oldPassword = "";
let params = "email=" + encodeURIComponent(oldEmail);
fetch("http://127.0.0.1:9090/getPasswordByEmail", {
            method: "POST",
            headers: {
                "Content-Type": "application/x-www-form-urlencoded"
            },
            body: params
        }).then(resp => resp.text()).then(text => {
            oldPassword = text;
            let name_input = document.querySelector("#user-name-input-edit");
            let email_input = document.querySelector("#user-email-input-edit");
            let passwordInput = document.querySelector("#user-password-input-edit");
            name_input.value = oldName;
            email_input.value = oldEmail;
            passwordInput.value = oldPassword;
        });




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

document.querySelector("#user-clean-btn-edit").addEventListener("click", function() {
    window.location.href = "../index.html";
});


document.querySelector("#user-seve-btn-edit").addEventListener("click", function() {
    let nameInput = document.querySelector("#user-name-input-edit");
    let emailInput = document.querySelector("#user-email-input-edit");
    let passwordInput = document.querySelector("#user-password-input-edit");
    if(nameInput.value === ""){
        nameInput.placeholder = "Enter name";
        return;
    }
    if(emailInput.value === ""){
        authorInput.placeholder = "Enter email";
        return;
    }
    if(passwordInput.value === ""){
        passwordInput.placeholder = "Enter password";
        return;
    }
    function userUpdate() {
        let updateParams = "Oldemail=" + encodeURIComponent(oldEmail) + 
                           "&email=" + encodeURIComponent(emailInput.value) + 
                           "&name=" + encodeURIComponent(nameInput.value) +
                           "&password=" + encodeURIComponent(passwordInput.value);
                           
        fetch("http://127.0.0.1:9090/updateUser", {
            method: "POST",
            headers: {
                "Content-Type": "application/x-www-form-urlencoded"
            },
            body: updateParams
        }).then(resp => resp.text()).then(text => {
            if(text === "1"){
                window.location.href = "../index.html";
            }
        });
    }
    let success = "0";
    let params = "";
    if(oldEmail !== emailInput.value){
        params = "email=" + encodeURIComponent(emailInput.value);
        fetch("http://127.0.0.1:9090/isUserExists",{
            method:"POST",
            headers: {
                "Content-Type": "application/x-www-form-urlencoded"
            },
            body : params
            }).then(resp => resp.text()).then(text => {
                if(text === "0"){
                    userUpdate();
                }
                else{
                    emailInput.value = "";
                    emailInput.placeholder = "This email already exists!";
                }
            })
    }
    else{
        userUpdate();
    }
    
});

document.querySelector("#user-delete-btn-edit").addEventListener("click", function() {
    let params = "email=" + encodeURIComponent(oldEmail);
    
    fetch("http://127.0.0.1:9090/deleteUser",{
    method:"POST",
    headers: {
        "Content-Type": "application/x-www-form-urlencoded"
    },
    body : params
    }).then(resp => resp.text()).then(text => {
        if(text === "1"){
            window.location.href = "../index.html";
        }
        else{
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