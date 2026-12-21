"use strict";

let main = null;

class Main {
    mqtthostname = "1.2.3.4";         // MQTT-Server goes here!!!
    mqtthostport = 9001;
    mqttclientID = "ID-" + Math.round(Math.random() * 1000);
    mqttsubscription = "Rewe/Pfand/";
    mqtttopicflaschen = this.mqttsubscription + "Flaschen";
    mqtttopictaschen = this.mqttsubscription + "Taschen";
    mqtttopicdatum = this.mqttsubscription + "Datum";

    flaschen = 0;
    taschen = 0;

    flaschenptr = null;
    taschenptr = null;
    mqttclient = null;

    //---------------
    constructor() {
        this.flaschenptr = document.getElementById("countflasche");
        this.taschenptr = document.getElementById("counttasche");

        this.mqttclient = new Paho.MQTT.Client(this.mqtthostname, this.mqtthostport, this.mqttclientID);
        this.mqttclient.onConnectionLost = this.onConnectionLost.bind(this);
        this.mqttclient.onMessageArrived = this.onMessageArrived.bind(this);
        this.mqttclient.connect(
            {
                onSuccess: this.onConnect.bind(this),
                keepAliveInterval: 30,
                reconnect: true
            });
    }

    //---------------
    onConnect(value) {
        console.log("mqtt connected");
        this.mqttclient.subscribe(this.mqttsubscription + "#");
    }

    //---------------
    onConnectionLost(value) {
        console.log("mqtt connection lost");
        // console.log(value);
    }

    //---------------
    onMessageArrived(value) {
        let wert = Number(value.payloadString);

        if (Number.isNaN(wert)) {
            wert = 0;
        }

        if (value.topic === this.mqtttopicflaschen) {
            this.flaschen = wert;
        } else
            if (value.topic === this.mqtttopictaschen) {
                this.taschen = wert;
            }

        this.display();
    }

    postDatum() {
        // Watt fürne Kackscheisse... kein Formatdings?
        let datumlong = new Date().toISOString();
        datumlong = datumlong.replace("T", " ");
        let idx = datumlong.indexOf(":");
        datumlong = datumlong.substring(0, idx + 3);
        this.mqttclient.send(this.mqtttopicdatum, datumlong, 0, true);
    }

    //---------------
    clickflasche(value) {
        this.flaschen = this.flaschen + value;
        this.flaschen = (this.flaschen < 0) ? 0 : this.flaschen;
        this.mqttclient.send(this.mqtttopicflaschen, this.flaschen.toString(), 0, true);
        this.postDatum();
    }

    //---------------
    clicktasche(value) {
        this.taschen = this.taschen + value;
        this.taschen = (this.taschen < 0) ? 0 : this.taschen;
        this.mqttclient.send(this.mqtttopictaschen, this.taschen.toString(), 0, true);
        this.postDatum();
    }

    display() {
        this.flaschenptr.innerHTML = this.flaschen;
        this.taschenptr.innerHTML = this.taschen;
    }
}

//---------------
function boot() {
    main = new Main();
}

//---------------
window.addEventListener("load", boot);