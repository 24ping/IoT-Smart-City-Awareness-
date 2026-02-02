
# CLAP Model Server Setup
This section showcases the requirement to run the model at the level of the python server. 

## Python Virtual Environment Setup

1. Create a virtual environment:
```bash
python3 -m venv venv
```

2. Activate the virtual environment:
```bash
# On macOS/Linux
source venv/bin/activate

# On Windows
venv\Scripts\activate
```

## Install Dependencies

Install the required packages from [File 1: Requirements.txt](/Documentation/Setup/Server/Requirement.txt) and run:
```bash
pip install -r requirements.txt
```

## Testing

### Model Loading

Run the unit test to verify the model runs correctly on the server from the [File 2: CLAP on the Server Test Unit](/Source-Code/Intergration-Tests/Server-Unit/ClapModel.py).
```bash
python ClapModel.py
```
