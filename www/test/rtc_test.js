const deviceInput = document.getElementById("deviceId");
const button = document.getElementById("loadFrame");

button.onclick = async () => {
    const deviceId = deviceInput.value;
    console.log(deviceId);
};


