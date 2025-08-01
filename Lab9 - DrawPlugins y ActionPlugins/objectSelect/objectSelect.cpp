// GLarena, a plugin based platform to teach OpenGL programming
// © Copyright 2012-2018, ViRVIG Research Group, UPC, https://www.virvig.eu
//
// This file is part of GLarena
//
// GLarena is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "objectSelect.h"
#include <QCoreApplication>


void ObjectSelect::encodeID(const unsigned int i, GLubyte * color) {
	// complete this method to encode the object index (i) as a color
    GLubyte R = i*10; // complete
    GLubyte G = i*10; // complete
    GLubyte B = i*10; // complete
    color[0] = R;
    color[1] = G;
    color[2] = B;
    color[3] = 255;
}

void ObjectSelect::decodeID(const GLubyte *color, unsigned int &i) {
	// complete this method to decode the object index from the color 
    unsigned int R = (unsigned int) color[0];
	// compute i from R, G, B
    i = R/10; // complete
}

void ObjectSelect::onPluginLoad() {
    std::cout << "[ObjectSelect plugin] Ctrl + Right Click - Select object" << std::endl;

    GLWidget &g = *glwidget();
    g.makeCurrent();

    // Creo el shader para la seleccion y lo guardo en programColor
    vsColor=new QOpenGLShader(QOpenGLShader::Vertex, this);
    vsColor->compileSourceFile("/home/alejandro/Documentos/G/NewViewer_1d403e6/plugins/objectSelect/objectSelect.vert");

    fsColor=new QOpenGLShader(QOpenGLShader::Fragment, this);
    fsColor->compileSourceFile("/home/alejandro/Documentos/G/NewViewer_1d403e6/plugins/objectSelect/objectSelect.frag");

    programColor = new QOpenGLShaderProgram(this);
    programColor->addShader(vsColor);
    programColor->addShader(fsColor);
    programColor->link();
    if (!programColor->isLinked())
        std::cout << "Shader link error" << std::endl;

    // Creo el shader para la bounding box y lo guardo en programBox
    vsBox=new QOpenGLShader(QOpenGLShader::Vertex, this);
	vsBox->compileSourceFile("/home/alejandro/Documentos/G/NewViewer_1d403e6/plugins/resaltatObjecteSeleccionat/boundingBox.vert");
	fsBox=new QOpenGLShader(QOpenGLShader::Fragment, this);
	fsBox->compileSourceFile("/home/alejandro/Documentos/G/NewViewer_1d403e6/plugins/resaltatObjecteSeleccionat/boundingBox.frag");
	programBox=new QOpenGLShaderProgram(this);
	programBox->addShader(vsBox);
	programBox->addShader(fsBox);
	programBox->link();

	cajaCreada=false;	// Al inicio no se ha creado el VAO de la bounding box
}

oid ObjectSelect::dibujarBoundingBox(int i) {
    if (i == -1) return; // No hay objeto seleccionado por lo que no hay que dibujar nada

    if (!cajaCreada) {	// Si es la primera vez que selecciono creo la bounding box normalizada
        createVAOBoundingBox();
        cajaCreada=true;
    }

    QMatrix4x4 MVP= camera()->projectionMatrix() * camera()->viewMatrix();
    programBox->setUniformValue("modelViewProjectionMatrix", MVP);

    const Object &obj = scene()->objects()[i];
    programBox->setUniformValue("boundingBoxMin",obj.boundingBox().min());
    programBox->setUniformValue("boundingBoxMax",obj.boundingBox().max());
    
    GLWidget &g = *glwidget();
    g.makeCurrent();
    g.glBindVertexArray(boundingBoxVAO);
    g.glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // activar pintar nomes linies
    g.glDrawArrays(GL_TRIANGLE_STRIP, 0, 36);
    g.glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // desactivar
    g.glBindVertexArray(0);
}

void ObjectSelect::createVAOBoundingBox() {
	GLWidget &g = *glwidget();
	g.makeCurrent();
	g.glGenVertexArrays(1, &boundingBoxVAO);
	g.glBindVertexArray(boundingBoxVAO);

	GLfloat vertices[] = {	// Truco poner todo X v Y v Z a (0,1) para fijar una cara, Ej, cara inferior Y = 0 siempre
		// Cara izquierda
		0,0,0,
		0,0,1,
		0,1,0,

		0,0,1,
		0,1,0,
		0,1,1,
		// Cara derecha
		1,0,0,
		1,0,1,
		1,1,0,
		
		1,0,1,
		1,1,0,
		1,1,1,
		// Cara inferior
		0,0,0,
		0,0,1,
		1,0,0,
		
		0,0,1,
		1,0,0,
		1,0,1,
		// Cara superior
		0,1,0,
		0,1,1,
		1,1,0,
		
		0,1,1,
		1,1,0,
		1,1,1,
		// Cara frontal
		0,0,0,
		0,1,0,
		1,0,0,
		
		0,1,0,
		1,0,0,
		1,1,0,
		// Cara trasera
		0,0,1,
		0,1,1,
		1,0,1,
		
		0,1,1,
		1,0,1,
		1,1,1
	};

	g.glGenBuffers(1, &boundingBoxVertexVBO);
	g.glBindBuffer(GL_ARRAY_BUFFER, boundingBoxVertexVBO);
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	g.glEnableVertexAttribArray(0);

	GLfloat colors[] = {
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0
	};
	
	g.glGenBuffers(1, &boundingBoxColorVBO);
	g.glBindBuffer(GL_ARRAY_BUFFER, boundingBoxColorVBO);
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW);
	g.glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, 0);
	g.glEnableVertexAttribArray(1);

	g.glBindVertexArray(0);
}

void ObjectSelect::selectDraw(GLWidget & g) {
    // (b)  // Borramos los buffers de color y profundidad
    g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);   

    // (c)  // Activamos los shaders que hemos creado en onPluginLoad() desactivando el shader por defecto
    programColor->bind();    

    // (d)  // Enviamos los uniforms al shader
    QMatrix4x4 MVP = camera()->projectionMatrix() * camera()->viewMatrix();
    programColor->setUniformValue("modelViewProjectionMatrix", MVP);

    // (e)  // Asignamos un color distinto a cada objeto para diferenciarlos
    for (unsigned int i=0; i<scene()->objects().size(); ++i){
        GLubyte color[4];
        encodeID(i,color);
        programColor->setUniformValue("color", QVector4D(color[0]/255.0, color[1]/255., color[2]/255., 1.0));
        drawPlugin()->drawObject(i);
    }
}

void ObjectSelect::mouseReleaseEvent(QMouseEvent* e) {
    // (a)
    if (!(e->button() & Qt::RightButton)) return;
    if (e->modifiers() & (Qt::ShiftModifier)) return;
    if (!(e->modifiers() & Qt::ControlModifier)) return;

    // Si estamos aquí es que se ha pulsado ctrl + click derecho

    GLWidget &g = *glwidget();
    g.makeCurrent();

    // (b) through (e)
    selectDraw(g);

    // (f)  // Leemos el color del pixel en la posición del ratón
    int x = e->x();
    int y = g.height() - e->y();
    GLubyte read[4];
    glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, read);

    // (g)  // Obtenemos el id del objeto a partir del color leído, si no es color de fondo lo marcamos como seleccionado
    if(read[3] == 255){
        // Not the background, thus an object has been selected
        unsigned int tmp;
        decodeID(read, tmp);
        scene()->setSelectedObject((int) tmp);  // Guardamos el id del objeto seleccionado
        std::cout << tmp << std::endl;
    } else {
        scene()->setSelectedObject(-1); // No hay objeto seleccionado por lo que guardamos -1
        std::cout << -1 << std::endl;
    }

    // (h)  // Repintamos la escena
    g.update();
}

void ObjectSelect::postFrame() {
    // Activamos el shader de la bounding box y le pasamos los uniforms
    programBox->bind();
    dibujarBoundingBox(scene()->selectedObject());  // Le paso el id del objeto seleccionado
    programBox->release();
}
