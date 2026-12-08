
## `render-backend-fastapi/README.md`

```markdown
# CowNect FastAPI Backend

This folder contains the CowNect backend API. <br>
The backend receives telemetry from the ground station, stores readings in PostgreSQL, and provides sensor data to the React frontend. <br>

## Deployment

This application is deployed as a web service on Render. <br>
Render can automatically build and deploy the backend whenever new code is pushed to the connected GitHub repository. <br>

The production deployment should use the `render-backend-fastapi` folder as its root directory. <br>

## Responsibilities

The backend performs the following tasks: <br>

- Receives telemetry readings from the ground station. <br>
- Validates incoming JSON data using Pydantic schemas. <br>
- Creates and stores records in the PostgreSQL `sensor_readings` table. <br>
- Returns stored readings to the React frontend. <br>
- Supports filtering readings by collar ID. <br>
- Limits the number of returned readings to prevent unnecessarily large responses. <br>
- Provides a health-check endpoint for deployment monitoring. <br>
- Enables CORS access for local development and the deployed React frontend. <br>

## Main Files

### `app/main.py`

Creates the FastAPI application and defines the API endpoints. <br>

### `app/database.py`

Reads the PostgreSQL connection URL from the `DATABASE_URL` environment variable, creates the SQLAlchemy engine, and manages database sessions. <br>

### `app/models.py`

Defines the SQLAlchemy model for the PostgreSQL `sensor_readings` table. <br>

### `app/schemas.py`

Defines the Pydantic request and response schemas used to validate API data. <br>

## API Endpoints

### Health Check

```text
GET /health