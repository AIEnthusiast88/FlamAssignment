const img = document.getElementById('frame') as HTMLImageElement;
const stats = document.getElementById('stats') as HTMLElement;
const toggle = document.getElementById('toggle') as HTMLButtonElement;
const effect = document.getElementById('effect') as HTMLSelectElement;

let mode = 0;
toggle.onclick = () => {
    mode = (mode + 1) % 2;
    stats.innerText = 'Mode: ' + (mode === 0 ? 'Static sample' : 'Simulated stream') + ' | FPS: ~12';
    if (mode === 1) {
        setInterval(() => {
            img.src = './sample_frame.png?rand=' + Math.random();
        }, 500);
    }
};

effect.onchange = () => {
    const val = effect.value;
    if (val === '1') {
        img.style.filter = 'grayscale(100%)';
    } else if (val === '2') {
        img.style.filter = 'invert(100%)';
    } else {
        img.style.filter = 'none';
    }
};
