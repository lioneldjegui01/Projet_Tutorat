import "./style.css";
import { initializeApp } from "firebase/app";
import { getDatabase, ref, push, set, onChildAdded } from "firebase/database";

const firebaseConfig = {
  apiKey: "AIzaSyA240XxLIWD9Ga_a48FhxIFQ8cA3cXd2FE",
  authDomain: "tutorat-71168.firebaseapp.com",
  databaseURL: "https://tutorat-71168-default-rtdb.firebaseio.com/",
  projectId: "tutorat-71168",
  storageBucket: "tutorat-71168.appspot.com",
  messagingSenderId: "566389974369",
  appId: "1:566389974369:web:348ecc33971a8bdba89120",
};

//initialize database
const app = initializeApp(firebaseConfig);

//reference your database
const database = getDatabase(app);

const transactionsListRef = ref(database, "transaction");

window.addEventListener("load", fetchData);

function fetchData() {
  onChildAdded(
    transactionsListRef,
    (snapshot) => {
      console.log("data");
      console.log(snapshot.key);

      const row = `
  <tr>
      <td>
         ${snapshot.key}
      </td>
      <td>
        ${snapshot.val()}
      </td>
  </tr>`;
      document.querySelector("tbody").innerHTML += row;
    },
    {
      onlyOnce: true,
    }
  );
}

function addTransaction(cardNumber, amount) 
{
  const newTransactionRef = push(transactionsListRef);
  set(ref(database, "transaction/" + cardNumber), parseInt(amount,10))
    .then(() => {
      const row = `
      <tr>
          <td>
             ${cardNumber}
          </td>
          <td>
            ${amount}
          </td>
      </tr>`;
      document.querySelector("tbody").innerHTML += row;
      document.querySelector(".alert").style.display = "block";

      setTimeout(() => {
        document.querySelector(".alert").style.display = "none";
      }, 1000);

      document.getElementById("contactForm").reset();
    })
    .catch((error) => {
      alert("Erreur d'enregistrement de la transaction");
    });
}

document.getElementById("contactForm").addEventListener("submit", submitForm);

function submitForm(e) 
{
  e.preventDefault();
  var cardNumber = getElementVal("cardNumber");
  var amount = getElementVal("amount");
  addTransaction(cardNumber, amount);
}

const getElementVal = (id) => {
  return document.getElementById(id).value;
};
