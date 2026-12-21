    // Step 1: Canvas aur WebGL context initialize
    var canvas = document.getElementById('webglCanvas');
    var gl = canvas.getContext('webgl') || canvas.getContext('experimental-webgl');

    if (!gl) {
        alert('WebGL not supported, please use a compatible browser.');
    } 
    // else {
    // //     gl.clearColor(0.0, 0.0, 0.0, 1.0); // Black background
    // //     gl.clear(gl.COLOR_BUFFER_BIT);
    // }

    Green
    gl.clearColor(0.0, 1.0, 0.0, 1.0);

    // Blue
    // gl.clearColor(0.0, 0.0, 1.0, 1.0);
