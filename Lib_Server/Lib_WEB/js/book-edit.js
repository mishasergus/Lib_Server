let savedTheme = localStorage.getItem('theme');
let oldName = localStorage.getItem('currentBookName');
let oldAuthor = localStorage.getItem('currentBookAuthor');
let oldQuantity = localStorage.getItem('currentBookQuantity');
let name_input = document.querySelector("#book-name-input-edit");
let author_input = document.querySelector("#book-author-input-edit");
let quantity_input = document.querySelector("#book-quantity-input-edit");
name_input.value = oldName;
author_input.value = oldAuthor;
quantity_input.value = oldQuantity;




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

document.querySelector("#book-clean-btn-edit").addEventListener("click", function() {
    window.location.href = "../index.html";
});

document.querySelector("#book-save-btn-edit").addEventListener("click", function() {
    let nameInput = document.querySelector("#book-name-input-edit");
    let authorInput = document.querySelector("#book-author-input-edit");
    let quantityInput = document.querySelector("#book-quantity-input-edit");
    if(nameInput.value === ""){
        nameInput.placeholder = "Enter name";
        return;
    }
    if(authorInput.value === ""){
        authorInput.placeholder = "Enter author";
        return;
    }
    if(quantityInput.value === "" || Number(quantityInput.value) < 0){
        quantityInput.value = "";
        quantityInput.placeholder = "Write possitive quantity";
        return;
    }
    function bookUpdate() {
        let updateParams = "Oldname=" + encodeURIComponent(oldName) + 
                           "&name=" + encodeURIComponent(nameInput.value) + 
                           "&author=" + encodeURIComponent(authorInput.value) + 
                           "&quantity=" + encodeURIComponent(quantityInput.value);
                           
        fetch("http://127.0.0.1:9090/updateBook", {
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
    if(oldName !== nameInput.value){
        params = "name=" + encodeURIComponent(nameInput.value);
        fetch("http://127.0.0.1:9090/isBookExists",{
            method:"POST",
            headers: {
                "Content-Type": "application/x-www-form-urlencoded"
            },
            body : params
            }).then(resp => resp.text()).then(text => {
                if(text === "0"){
                    bookUpdate();
                }
                else{
                    nameInput.value = "";
                    nameInput.placeholder = "This name already exists!";
                }
            })
    }
    else{
        bookUpdate();
    }
    
});
document.querySelector("#book-delete-btn-edit").addEventListener("click", function() {
    let params = "name=" + encodeURIComponent(oldName);
    fetch("http://127.0.0.1:9090/isBookInSomeone",{
            method:"POST",
            headers: {
                "Content-Type": "application/x-www-form-urlencoded"
            },
            body : params
            }).then(resp => resp.text()).then(text => {
                if(text === "0"){                    
                    fetch("http://127.0.0.1:9090/deleteBook",{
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
