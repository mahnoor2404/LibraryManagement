// Tab switching
function showTab(tabName) {
    document.querySelectorAll('.tab-btn').forEach(btn => btn.classList.remove('active'));
    document.querySelectorAll('.section').forEach(section => section.classList.remove('active'));
    
    if (tabName === 'books') {
        document.querySelectorAll('.tab-btn')[0].classList.add('active');
        document.getElementById('books-section').classList.add('active');
        loadBooks();
    } else {
        document.querySelectorAll('.tab-btn')[1].classList.add('active');
        document.getElementById('members-section').classList.add('active');
        loadMembers();
    }
}

// ========== BOOKS FUNCTIONS ==========

// Load all books
async function loadBooks() {
    try {
        const response = await fetch('/api/books');
        const result = await response.json();
        
        if (result.success) {
            displayBooks(result.data);
        } else {
            alert('Error loading books: ' + result.error);
        }
    } catch (error) {
        alert('Error connecting to server');
    }
}

// Display books in table
function displayBooks(books) {
    const tbody = document.getElementById('booksList');
    tbody.innerHTML = '';
    
    books.forEach(book => {
        const row = tbody.insertRow();
        row.innerHTML = `
            <td>${book.bookID}</td>
            <td>${book.title}</td>
            <td>${book.author}</td>
            <td>${book.category}</td>
            <td>${book.quantity}</td>
            <td class="${book.isAvailable ? 'available' : 'not-available'}">
                ${book.isAvailable ? 'Available' : 'Not Available'}
            </td>
            <td>
                <button class="action-btn edit-btn" onclick="editBook(${book.bookID})">Edit</button>
                <button class="action-btn delete-btn" onclick="deleteBook(${book.bookID})">Delete</button>
            </td>
        `;
    });
}

// Show add book form
function showAddBookForm() {
    document.getElementById('addBookForm').style.display = 'block';
}

// Hide add book form
function hideAddBookForm() {
    document.getElementById('addBookForm').style.display = 'none';
    clearBookForm();
}

// Clear book form
function clearBookForm() {
    document.getElementById('bookID').value = '';
    document.getElementById('bookTitle').value = '';
    document.getElementById('bookAuthor').value = '';
    document.getElementById('bookCategory').value = '';
    document.getElementById('bookQuantity').value = '';
}

// Add new book
async function addBook() {
    const bookData = {
        bookID: document.getElementById('bookID').value,
        title: document.getElementById('bookTitle').value,
        author: document.getElementById('bookAuthor').value,
        category: document.getElementById('bookCategory').value,
        quantity: document.getElementById('bookQuantity').value
    };
    
    // Validate
    for (let key in bookData) {
        if (!bookData[key]) {
            alert('Please fill all fields');
            return;
        }
    }
    
    try {
        const response = await fetch('/api/books', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify(bookData)
        });
        
        const result = await response.json();
        
        if (result.success) {
            alert('Book added successfully!');
            hideAddBookForm();
            loadBooks();
        } else {
            alert('Error: ' + result.error);
        }
    } catch (error) {
        alert('Error connecting to server');
    }
}

// Delete book
async function deleteBook(id) {
    if (!confirm('Are you sure you want to delete this book?')) return;
    
    try {
        const response = await fetch(`/api/books/${id}`, {
            method: 'DELETE'
        });
        
        const result = await response.json();
        
        if (result.success) {
            alert('Book deleted successfully!');
            loadBooks();
        } else {
            alert('Error: ' + result.error);
        }
    } catch (error) {
        alert('Error connecting to server');
    }
}

// Search books
function searchBooks() {
    const searchTerm = document.getElementById('searchBook').value.toLowerCase();
    const rows = document.getElementById('booksList').getElementsByTagName('tr');
    
    for (let row of rows) {
        const title = row.cells[1]?.textContent.toLowerCase() || '';
        const author = row.cells[2]?.textContent.toLowerCase() || '';
        const category = row.cells[3]?.textContent.toLowerCase() || '';
        
        if (title.includes(searchTerm) || author.includes(searchTerm) || category.includes(searchTerm)) {
            row.style.display = '';
        } else {
            row.style.display = 'none';
        }
    }
}

// ========== MEMBERS FUNCTIONS ==========

// Load all members
async function loadMembers() {
    try {
        const response = await fetch('/api/members');
        const result = await response.json();
        
        if (result.success) {
            displayMembers(result.data);
        } else {
            alert('Error loading members: ' + result.error);
        }
    } catch (error) {
        alert('Error connecting to server');
    }
}

// Display members in table
function displayMembers(members) {
    const tbody = document.getElementById('membersList');
    tbody.innerHTML = '';
    
    members.forEach(member => {
        const row = tbody.insertRow();
        row.innerHTML = `
            <td>${member.memberID}</td>
            <td>${member.name}</td>
            <td>${member.department}</td>
            <td>${member.contact}</td>
            <td>
                <button class="action-btn edit-btn" onclick="editMember(${member.memberID})">Edit</button>
                <button class="action-btn delete-btn" onclick="deleteMember(${member.memberID})">Delete</button>
            </td>
        `;
    });
}

// Show add member form
function showAddMemberForm() {
    document.getElementById('addMemberForm').style.display = 'block';
}

// Hide add member form
function hideAddMemberForm() {
    document.getElementById('addMemberForm').style.display = 'none';
    clearMemberForm();
}

// Clear member form
function clearMemberForm() {
    document.getElementById('memberID').value = '';
    document.getElementById('memberName').value = '';
    document.getElementById('memberDept').value = '';
    document.getElementById('memberContact').value = '';
}

// Add new member
async function addMember() {
    const memberData = {
        memberID: document.getElementById('memberID').value,
        name: document.getElementById('memberName').value,
        department: document.getElementById('memberDept').value,
        contact: document.getElementById('memberContact').value
    };
    
    // Validate
    for (let key in memberData) {
        if (!memberData[key]) {
            alert('Please fill all fields');
            return;
        }
    }
    
    try {
        const response = await fetch('/api/members', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify(memberData)
        });
        
        const result = await response.json();
        
        if (result.success) {
            alert('Member added successfully!');
            hideAddMemberForm();
            loadMembers();
        } else {
            alert('Error: ' + result.error);
        }
    } catch (error) {
        alert('Error connecting to server');
    }
}

// Delete member
async function deleteMember(id) {
    if (!confirm('Are you sure you want to delete this member?')) return;
    
    try {
        const response = await fetch(`/api/members/${id}`, {
            method: 'DELETE'
        });
        
        const result = await response.json();
        
        if (result.success) {
            alert('Member deleted successfully!');
            loadMembers();
        } else {
            alert('Error: ' + result.error);
        }
    } catch (error) {
        alert('Error connecting to server');
    }
}

// Search members
function searchMembers() {
    const searchTerm = document.getElementById('searchMember').value.toLowerCase();
    const rows = document.getElementById('membersList').getElementsByTagName('tr');
    
    for (let row of rows) {
        const name = row.cells[1]?.textContent.toLowerCase() || '';
        const dept = row.cells[2]?.textContent.toLowerCase() || '';
        
        if (name.includes(searchTerm) || dept.includes(searchTerm)) {
            row.style.display = '';
        } else {
            row.style.display = 'none';
        }
    }
}

// Edit functions (to be implemented)
function editBook(id) {
    alert('Edit book ' + id + ' - Feature coming soon!');
}

function editMember(id) {
    alert('Edit member ' + id + ' - Feature coming soon!');
}

// Load books by default when page loads
window.onload = function() {
    showTab('books');
};